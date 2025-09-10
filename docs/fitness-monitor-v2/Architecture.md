# Fitness Monitor v2.0 Architecture

## Overview

The v2.0 architecture separates responsibilities into cohesive FreeRTOS tasks and supporting modules protected by lightweight mutexes. The design goals are:
- Deterministic, bounded-latency sampling of sensors (accelerometer + ADC)
- Non-blocking UI responsiveness (buttons, switch, display refresh)
- Separation of data acquisition, signal processing, state management, and presentation
- Clear extension points for future sensors / communication channels
- Robust UART command handling without impacting timing of core acquisition tasks

## Architectural Justification

| Concern | Strategy | Rationale |
|---------|----------|-----------|
| Sensor sampling jitter | Dedicated high(er)-rate acclProcess / accel publishing tasks | Keeps filtering and queue transfer isolated from slower logic/display work |
| Step detection correctness | Split raw sample acquisition (acclProcessTask) from aggregation (accelTask queue) and threshold logic (workoutTask) | Simplifies tuning thresholds; avoids blocking ISR-like timing needs |
| UI latency | Button & switch scan tasks at moderate rate; state update tasks separate | Debouncing / scanning does not block state transitions or display |
| Display flicker / blocking | Single displayTask at 5 Hz builds frame from shared state | Predictable refresh, bounded OLED writes |
| Goal potentiometer noise | Separate poll (workoutGoalPollTask) and logic smoothing (workoutGoalUpdateTask) | Reduces coupling between ADC ISR polling and goal conversion/rounding |
| UART robustness | Low-priority commsTask with bounded buffer, stateless parse each period | Prevents bursty UART RX from starving higher-priority real-time tasks |
| Data races | Fine-grained mutexes per mutable shared datum/group | Minimises critical section length; supports concurrent readers/writers |
| Extensibility | Clear layering (HAL -> manager -> logic -> presentation) | New sensors add parallel manager + logic tasks with minimal ripple |

## Task Architecture Diagram

```mermaid
flowchart LR
    subgraph Acquisition
        AP[acclProcessTask 200Hz] --> AVG[AverageBuffers]
        AT[accelTask 50Hz] --> Q[AccelQueue]
        GP[workoutGoalPollTask 33Hz] --> ADC[ADCBuffer]
    end

    AVG --> AT
    Q --> WT[workoutTask evt]
    WT --> ST[Steps]
    ADC --> GU[workoutGoalUpdateTask 5Hz]
    ST --> GR[workoutGoalReachedTask evt]

    subgraph Input
        BT[buttonTask 20ms] --> BQ[ButtonQ]
        BU[btnUpdateStateTask evt] --> DS[DisplayState]
        BU --> RT[resetTask evt]
        SW[switchUpdateTask 100ms] --> SQ[SwitchQ]
        SS[switchStateUpdateTask evt] --> DS
    end
    BQ --> BU
    SQ --> SS

    subgraph Presentation
        DT[displayTask 5Hz] --> OLED[OLED]
    end

    subgraph Comms
        CT[commsTask 10Hz] --> UART[UART0]
    end

    ST --> DT
    DS --> DT
    GU --> DT
    ST --> CT
    DS --> CT
    GU --> CT
    GR --> DT
```

### Task Role Summary (Updated)

Legend: Higher numeric priority = higher scheduling priority (FreeRTOS). Stack sizes shown are configured words (as defined in `step_counter_main.c`).

| Task | Priority | Stack | Period / Trigger | Role | Key Shared Data | Sync Primitives | Failure Impact |
|------|----------|-------|------------------|------|-----------------|-----------------|----------------|
| acclProcessTask | 3 | 128 | 5 ms (200 Hz) | Read raw accelerometer; fill moving averages | axis ring buffers | Per-axis mutexes | Stale / noisy samples propagate |
| accelTask | 3 | 128 | 20 ms (50 Hz) | Publish smoothed vector to queue | accel_queue | Queue send | Downstream step detection stalls |
| workoutTask | 3 | 512 | On accel_queue recv | Step detect, goal track, timing | steps, goal, timers | Mutexes (steps, goal, time) | Steps/time freeze; no goal events |
| workoutGoalReachedTask | 3 | 512 | Semaphore (goal reached) | Flash message, post-goal holdoff | steps, goal | Binary semaphore + getters | User lacks goal feedback |
| workoutGoalPollTask | 2 | 128 | 30 ms (~33 Hz) | Poll ADC & update raw buffer | ADC internal | Internal ADC module | Goal knob unresponsive |
| workoutGoalUpdateTask | 3 | 128 | 200 ms (5 Hz) | Convert averaged ADC to rounded new_goal | new_goal | Mutex | Goal adjustment lag |
| buttonTask | 2 | 128 | 20 ms (scan) | Debounce & enqueue button presses | button_q | Queue send | UI input ignored |
| btnUpdateStateTask | 3 | 128 | On button_q recv | Apply button semantics (modes, units, goal set) | display state, goals, steps | Mutexes | UI state stuck |
| resetTask | 2 | 128 | Semaphore (DOWN long press) | Countdown & perform workout reset | steps, goal, display flash | Semaphore + mutexes | Cannot reset workout |
| switchUpdateTask | 2 | 128 | 100 ms | Sample physical switch | switch_q | Queue send | Debug mode stuck |
| switchStateUpdateTask | 3 | 128 | On switch_q recv | Update debug/operational mode flag | debug flag | Mutex | Cannot enter/exit debug |
| displayTask | 4 | 128 | 200 ms (5 Hz) | Compose & render OLED frame / flash msgs | display_mode, units, steps, goal | Mutexed getters | Stale / blank display |
| commsTask | 1 | 256 | 100 ms (10 Hz) | Parse one UART JSON cmd & respond | All exported state | Module APIs + mutexes | Host control unresponsive |

Observations:
- `displayTask` has highest priority among functional tasks to minimise display latency without starving acquisition (moderate frequency + short execution path).
- `commsTask` intentionally lowest to ensure host interaction never interferes with real-time sensing.
- Event-driven tasks (`workoutGoalReachedTask`, `btnUpdateStateTask`, `resetTask`, `switchStateUpdateTask`) block on semaphores/queues, contributing negligible CPU unless events occur.
- Stack sizes for logic-heavy tasks (`workoutTask`, `workoutGoalReachedTask`) are larger (512) to accommodate math and string formatting.

### Scheduling Adequacy

Worst-case ready set: simultaneous wake of `acclProcessTask`, `accelTask`, and `displayTask`. With short bounded sections (no blocking I/O) and distinct priorities (display > accl/accel), starvation risk is low. Queue and semaphore operations are O(1). CPU utilisation remains below threshold given low duty cycles (empirical measurement recommended for final report).

## Shared Data & Synchronisation Structure

Each mutable aggregate is protected by a dedicated mutex pointer created at initialisation. This keeps critical sections tiny (simple load/store) and reduces contention, as most tasks touch disjoint pieces of state.

## Scheduling & Timing

| Resource | Rate / Deadline | Justification |
|----------|-----------------|---------------|
| Accelerometer sampling (raw) | 200 Hz (5 ms period) | Provides oversampling for noise reduction and timely step edge capture |
| Published acceleration snapshot | 50 Hz (20 ms) | Adequate temporal resolution for human gait (~1–3 Hz) while reducing queue traffic |
| Step detection latency | < 25 ms worst-case | Ensures near-real-time UI updates and goal detection feedback |
| Button scan | 50 Hz | Debounce margin and responsive feel (<40 ms human perception threshold) |
| Switch scan | 10 Hz | Mode changes are infrequent; lower rate saves CPU |
| Display refresh | 5 Hz | Human-readable without flicker; reduces OLED writes |
| UART command handling | 10 Hz poll | Keeps comms low priority; worst-case 100 ms round-trip acceptable for configuration |
| ADC poll | ~33 Hz | Smooth potentiometer response without jitter |
| Goal logic update | 5 Hz | User cannot meaningfully turn dial faster than update tempo |

## Module Layering

1. Hardware Abstraction (HAL): Direct register/I2C/ADC/OLED/UART interactions
2. Data Acquisition: `acclProcessTask`, `workoutGoalPollTask`, switch & button scan
3. Processing / Logic: `workoutTask`, `workoutGoalUpdateTask`, button/switch state tasks
4. State Management: `display_manager`, `goal`, `accl_manager`
5. Presentation: `displayTask`
6. Integration / External Control: `commsTask` (JSON protocol)

This layering enables unit testing of logic/state modules independently of hardware and supports mocking at the HAL boundary.

## Module Dependency Graph

The following diagrams show (1) static compile-time include dependencies between major modules and (2) a simplified runtime data dependency focus (excluding those already shown in the Task Architecture diagram). Keeping dependencies acyclic (except where noted) helps maintainability and test isolation.

### 1. Static (Compile-Time) Include Dependencies

```mermaid
flowchart LR
    subgraph App
        main(step_counter_main)
        workout
        wireless_control
        average
        mutex
        input_manager
    end

    subgraph Device
        accl_manager
        display_manager
        comms
        ADC_read
        buttons
        switch

    end

    subgraph HAL
        accl_HAL
        OLED_HAL
        comms_protocol
        button_HAL
        switch_HAL
        ADC_HAL
    end

    main --> accl_manager
    main --> workout
    main --> display_manager
    main --> input_manager
    main --> comms

    accl_manager --> accl_HAL
    accl_manager --> average
    accl_manager --> mutex

    workout --> accl_manager
    workout --> ADC_read --> ADC_HAL
    workout --> display_manager
    workout --> mutex

    display_manager --> OLED_HAL
    display_manager --> workout
    display_manager --> accl_manager
    display_manager --> mutex

    input_manager --> buttons --> button_HAL
    input_manager --> switch --> switch_HAL
    input_manager --> display_manager
    input_manager --> workout
    input_manager --> mutex

    comms --> comms_protocol
    comms --> wireless_control
    comms --> input_manager

    average --> mutex
```

Notes:
- The arrows point from a module to the headers it includes (depends on).
- A circular dependency exists between `display_manager` and `workout` (each includes the other's header). This is currently benign due to header include guards but increases coupling. Consider extracting a minimal shared state interface (e.g. `workout_state.h`) to break the cycle.
- `step_counter_main` depends on top-level manager modules only (good for layering).

### 2. Runtime Data / Control Dependencies

This complements the earlier task diagram by focusing on key shared objects (queues, semaphores) abstracted at module level.

```mermaid
flowchart LR
    AP[accl_manager: acclProcessTask] -->|samples| AVG_BUF[average buffers]
    AVG_BUF -->|smoothed vec3| ACCEL_Q[(accel_queue)]
    ACCEL_Q --> workout
    workout -->|steps/goal/time getters| display_manager
    workout -->|steps/goal/time getters| comms
    input_manager -->|mode/unit changes| display_manager
    input_manager -->|debug/goal reset| workout
    display_manager -->|render state| OLED_HAL
    comms -->|JSON cmds| workout
    comms -->|toggle/debug cmds| input_manager
```

Rationale:
- Highlights unidirectional flow of sensor data (accl -> average -> queue -> workout -> presentation / comms).
- Shows where user input (buttons/switch/UART) can mutate state feeding into presentation.
 - Confirms no reverse dependency from lower hardware abstraction modules back into higher layers.

### Dependency Risk & Improvement Opportunities

| Issue | Impact | Mitigation |
|-------|--------|------------|
| `workout` <-> `display_manager` include cycle | Harder to unit test independently; potential hidden coupling | Introduce thin `workout_api.h` consumed by display; remove display includes from `workout.c` (use callbacks or observers) |
| `comms` depends on `input_manager` for debug mode queries | Blurs separation of concerns | Move debug flag into a dedicated `system_state` module queried by both |
| Multiple modules include `mutex.h` directly | Widespread locking pattern risk of inconsistency | Provide higher-level accessor functions encapsulating locks where feasible |
| Direct inclusion of HAL headers across many modules | Increases surface area if HAL changes | Funnel hardware access through manager wrappers (already done for most; continue consolidating) |

These refinements would further enforce layering and reduce long-term maintenance cost.

