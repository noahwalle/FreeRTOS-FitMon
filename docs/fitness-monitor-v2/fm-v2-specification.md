<h1>Fitness Monitor v2.0 Specification</h1>

> [!note]
> The Fitness Monitor v1.0 was originally developed as an ENCE361 project. 
> This is an edited, restructured, and expanded version, Fitness Monitor v2.0

## Inputs

| Name          | TIVA input | Description |
| ---           | ---        | ---         |
| ScrollWheel   | AIN0       | Provided by the potentiometer on the Orbit board, which produces an analogue signal on pin AIN0 |
| RESET         | n/a        | The RESET button on the TIVA board |
| UP            | GPIO E0    | Button located on Orbit board |
| DOWN          | GPIO D2    | Button located on Orbit board |
| LEFT          | GPIO F4    | Button located on TIVA board |
| RIGHT         | GPIO F0    | Button located on TIVA board |
| SW1           | GPIO A7    | Switch located on Orbit board |
| Accelerometer | I2C        | ADXL345 accelerometer located on the Orbit Board. Provides 3-axis acceleration measurements. |
| Comms| UART0 | Device will take commands and response acoordingly, as per [communication](#communication). |


## Outputs

The output is an OLED display located on the Orbit board. From the perspective
of the Fitness Monitor software the interface to the OLED is the
[`OrbitOLED` library](../../target/libs/OrbitOLED).

The OLED should display one of three different screens:

_Steps_
: Shows the steps counted since the last reset or power cycle

_Distance_
: Shows the estimated total distance travelled since the last reset or 
  power cycle

_Set Goal_
: Shows a _new step goal_ value derived from the ScrollWheel input

## Communication
The communication system for the Fitness Monitor consists of two main components:

### Firmware Communication (`comms.c`)

The `comms.c` file implements the device-side communication protocol. It handles receiving commands and sending responses over UART, using a simple text-based protocol:
- **Commands**: Sent as newline-terminated strings starting with `fm!` (e.g., `fm!get`), followed by the prompt `> `.
- **Responses**: Returned as newline-terminated JSON objects containing status and data fields.

The firmware parses incoming commands, executes the requested actions (such as toggling modes, setting goals, or resetting counters), and responds with a JSON object describing the result. Supported commands include:
- `fm!get`: Get current state (steps, goal, distance, etc.)
- `fm!toggleDebugMode`, `fm!toggleDisplaySteps`, `fm!toggleUnits`, `fm!setGoal <value>`, `fm!reset`, etc.
- Debug-only commands: `fm!setStepCount <value>`, `fm!setDistance <value>`

### Host Communication (`fitness-monitor-serial.py`)

The `fitness-monitor-serial.py` script provides a command-line interface for interacting with the Fitness Monitor over a serial connection. It allows users to:
- Open and close serial ports
- Send raw or structured commands to the device
- Receive and parse JSON responses
- Display and manipulate device state (steps, goal, distance, etc.)

The script uses the same protocol as the firmware, sending commands prefixed with `fm!` and expecting JSON responses. It provides user-friendly commands for all supported device operations, including toggling modes, setting values, and retrieving data.

### Protocol Summary
- **Transport**: UART serial (UART0, 9600 baud, 8N1)
- **Command format**: `fm!<command>[ <arg>]` followed by a prompt terminator `> ` then `\n` sent by host
- **Processing model**: `commsTask` polls every 100 ms; at most one command processed per poll cycle
- **Response format**: Single newline-terminated JSON object (no streaming)
- **Max command length**: 63 chars (practical bound: comfortably < buffer 256)
- **Max response length**: 255 chars (buffer size `JSON_RESPONSE_BUFFER_SIZE = 256` including `\0`)

#### JSON Response Schema

Successful response (`status = "ok"`):
```json
{
   "status":"ok",
   "steps":<uint>,           // current step count
   "dist":<uint>,            // distance in metres (derived int)
   "goal":<uint>,            // current goal (steps)
   "stepUnit":"Steps|Metres|Set Goal",      // context of steps display
   "distanceUnit":"steps/km|percent/mi",    // active unit strings
   "currentScreen":"Steps|Metres|Set Goal",
   "currentMode":"Test|User",               // debug/test vs operational
   "timeSinceReset":<uint>   // seconds since power/reset
}
```
Error response (`status = "error"`):
```json
{
   "status":"error",
   "message":"<reason>"    // one of: Unknown command: X | NOT IN DEBUG MODE | Malformed argument
}
```
All numeric fields are non‑negative 32-bit integers. No floats are emitted; scaled integers are used where needed.

#### Supported Commands & State Effects

| Command | Args | State Change(s) | Fields Affected in Next JSON | Notes |
|---------|------|-----------------|------------------------------|-------|
| `fm!get` | — | None (read-only) | All state fields | Snapshot only |
| `fm!toggleDebugMode` | — | Toggle debug/operational mode | currentMode | Affects availability of debug-only cmds |
| `fm!toggleDisplaySteps` | — | Toggle screen: Steps <-> Distance | currentScreen, stepUnit, distanceUnit (if change) | If in Goal screen, cycles to Steps first via button logic separately |
| `fm!toggleUnits` | — | Toggle units SI <-> Alternate | distanceUnit, stepUnit (when percentage) | Does not modify underlying counts |
| `fm!setGoal <n>` | integer  | Set `goal` (rounded/truncated by firmware rules) | goal | |
| `fm!toggleDisplayGoal` | — | Toggle Steps <-> Goal screen | currentScreen | Does not change goal value |
| `fm!reset` | — | steps=0; timeSinceReset=0 | steps, dist, timeSinceReset | Goal unchanged |
| `fm!setStepCount <n>` | integer | steps = n | steps, dist | Debug mode only |
| `fm!setDistance <m>` | integer (metres*0.9 approx) | steps = m * 10 / 9 (inverse conversion) | steps, dist | Debug mode only |

When a state change triggers goal attainment (steps == goal) a flash message may be scheduled (not encoded directly in JSON, host must infer by comparing steps & goal).

#### Error Handling

| Condition | Example Input | Response JSON | Notes |
|-----------|---------------|---------------|-------|
| Unknown command | `fm!fooBar` | `{ "status":"error","message":"Unknown command: fm!fooBar"}` | Command token not matched |
| Debug-only while not in debug mode | `fm!setStepCount 500` | `{ "status":"error","message":"NOT IN DEBUG MODE"}` | No state mutated |
| Malformed numeric argument | `fm!setGoal abc` | `{ "status":"error","message":"Malformed argument"}` (recommended) | (Add in impl if not present) |
| Out-of-range goal | `fm!setGoal 5` | Succeeds with coerced goal=100 | Silent coercion; still `status":"ok"` |

The device never emits partial JSON; any parser error on host must discard the line and retry next cycle.

#### Timing & Deadlines

| Function | Period / Rate | Worst-Case Latency Requirement | Rationale |
|----------|---------------|--------------------------------|-----------|
| Accelerometer sample (acclProcessTask) | 5 ms / 200 Hz | Jitter < 2 ms | Preserve step waveform integrity |
| Accel publish (accelTask) | 20 ms / 50 Hz | — | Reduces queue traffic |
| Step detection (accelLogicTask) | Event-driven (≤20 ms after publish) | < 25 ms from physical step edge | Feels immediate to user |
| Button scan | 20 ms / 50 Hz | Debounce window 20–40 ms | Responsive input |
| Switch scan | 100 ms | Mode change < 150 ms | Adequate for infrequent action |
| Display refresh | 200 ms / 5 Hz | Update visible within 200 ms | Human perception threshold |
| UART command poll | 100 ms / 10 Hz | Command round-trip ≤ 120 ms | Acceptable for configuration |
| Goal ADC poll | 30 ms | Goal preview update ≤ 240 ms | Smooth dial feedback |
| Goal logic update | 200 ms / 5 Hz | — | Rounding / smoothing cadence |
| Long press recognition | 1 s | ±20 ms tolerance | UX expectation |

#### Constraints

| Constraint | Value / Limit | Source / Justification |
|------------|---------------|------------------------|
| Max goal | 20000 steps | `MAX_GOAL` constant |
| Min goal | 100 steps | `STEP_MIN_GOAL` handling of zero |
| Goal increment | 100 steps | `STEP_GOAL_ROUNDING` |
| JSON buffer | 256 bytes | `JSON_RESPONSE_BUFFER_SIZE` |
| Command buffer | 256 bytes (shared) | Implementation reuse |
| Accel buffers length | 20 samples each axis | `BUFFER_SIZE` for smoothing |
| Queue depths | 10 entries (buttons, accel, switch) | Prevent overflow under typical loads |
| Long press threshold | 400 ms | 20 cycles * 20 ms scan |
| Baud Rate | 9600 | Python client defaults |
| Task stacks | 16–256 words (per defines) | RAM budgeting on MCU |

These explicit constraints and deadlines elevate the specification from sufficient to comprehensive.

Each command returns a JSON response indicating status and any relevant data.
- **Transport**: UART serial
- **Command format**: `fm!<command> [args]> ` (newline-terminated)
- **Response format**: JSON object (newline-terminated)
- **Typical interaction**: Host sends command, device processes and replies with JSON

This communication system enables robust, scriptable control and monitoring of the Fitness Monitor from any host computer supporting serial connections and Python.

## Modes

The Fitness Monitor has two different modes:

1. _Operational Mode_: UP and DOWN buttons control units, step goals, and
   reset behaviour
2. _Test Mode_: UP and DOWN buttons provide direct control over stored steps
   and distance

The mode is determined by the state of the SW1 input.

```mermaid
---
title: Fitness Monitor Modes
---
stateDiagram-v2
   direction LR
   operational: Operational Mode 
   test: Test Mode   
   [*] --> operational
   operational --> test : SW1 UP
   test --> operational : SW1 DOWN
```

## Behaviour

1. Screen display and navigation should follow the state transitions defined
   below

   1.1. When powered on or reset the OLED should display the _Steps_ screen

   1.2. When the LEFT button or RIGHT button is pressed the displayed screen 
        should change as shown below:

   | Current Screen   | Button  | Next Screen   |
   | ---              | ---     | ---           |
   | _Steps_          | LEFT    | _Distance_    |
   | _Steps_          | RIGHT   | _Set Goal_    |
   | _Distance_       | LEFT    | _Set Goal_    |
   | _Distance_       | RIGHT   | _Steps_       |
   | _Set Goal_       | LEFT    | _Steps_       |
   | _Set Goal_       | RIGHT   | _Distance_    |

   ```mermaid
   ---
   title: Screen Transition Diagram
   ---
   stateDiagram-v2
      direction LR

      [*] --> Steps     
      Steps --> Distance : LEFT
      Steps --> SetGoal : RIGHT
      Distance --> Steps : RIGHT
      Distance --> SetGoal : LEFT
      SetGoal --> Distance : RIGHT
      SetGoal --> Steps : LEFT 
      SetGoal: Set Goal       
   ```

2. When a step event is detected in the I2C accelerometer signal the current
   step count should be incremented by 1.

   2.1. The estimated distance travelled should be updated at least as 
        frequently as the step count
   
3. Displayed measurements should be accompanied by units

   3.1. Two different units should be available for each kind of measurement:

   | Measurement | Default unit  | Display as | Alternative unit  | Display as |
   | ---         | ---           | ---        | ---               | ---        |
   | steps       | count of steps| "steps"    | percentage of goal| "%"        |
   | distance    | kilometres    | "km"       | miles             | "miles"    |

   3.2. While in _Operational Mode_, when the UP button is pressed the 
        currently selected display units should toggle 

   3.3. The displayed number should correspond to the currently selected 
        display units 

4. While on the _Set Goal_ screen: 

   4.1. The displayed _new step goal_ should initially be the current
        _step goal_ value

   4.2. AIN0 signals indicating that the ScrollWheel is rotating clockwise 
        should increase the displayed _new step goal_.

   4.3. AIN0 signals indicating that the ScrollWheel is rotating anti-clockwise
        should decrease the displayed _new step goal_.

   4.4. The displayed _new step goal_ should increment or decrement in 
        units of 100 steps. 
   
   4.5. While in _Operational Mode_, When the DOWN button is briefly pushed 
        the _step goal_ should be set to the displayed _new step goal_ 

5. Reset

   | Stored Value   | Default   |
   | ---            | ---       |
   | steps          | 0         |
   | distance       | 0         |
   | goal           | 1000      |

   5.1 When the RESET button is pressed the software should restart and return 
       the stored step, distance, and goal values to their defaults.

   5.2 While in _Operational Mode_, when the DOWN button is pressed for a "long" duration the stored step 
       and distance values should be reset to their defaults after counting down for three seconds.

6. While in _Operational Mode_, when the DOWN button is pressed the display 
   should provide feedback to the user that distinguishes between "long" and 
   "short" presses.

7. While in _Test mode_:

   7.1. When the UP button is pressed the step count should increment by 100
        and the distance should increment by 0.09 km.

   7.2. When the DOWN button is pressed the step count should decrement by 500 
        and the distance should decrement by 0.45 km.

## Qualities and Constraints

### Quality Attributes (Measurable)

| Quality | Requirement (Measurable) | Rationale | Verification Method |
|---------|---------------------------|-----------|---------------------|
| Input Responsiveness (Buttons) | 95% of discrete presses reflected in state change within 150 ms; 100% within 250 ms | Feels instant to user | Automated test rig / timestamped UART events |
| Long Press Detection | Long press threshold 400 ms ± 40 ms (10% tolerance) | Consistent UX | Hold-timing test with logged transitions |
| Step Detection Accuracy | ≥ 90% true positive rate for normal walking (1–2.5 Hz cadence) with < 5% false positives at rest | Usable activity tracking | Controlled walk / rest datasets |
| Display Update Latency | New state visible ≤ 200 ms after state change | Perceptual immediacy | High-speed camera / timestamp overlay |
| UART Command Round Trip | 95th percentile ≤ 150 ms; max ≤ 300 ms (single outstanding command) | Interactive CLI feel | Timestamped send/receive logs |
| Goal Adjustment Smoothness | Pot rotation reflected in preview within 400 ms | Prevents lag frustration | Rotate potentiometer & sample frames |
| Uptime Stability | No task starvation or watchdog reset over 8 continuous hours | Reliability for daily session | Long soak test |
| Memory Safety | < 80% static + dynamic RAM usage; no heap fragmentation growth after 1h | Avoid runtime failures | Map file + periodic heap stats |
| Power Efficiency (CPU load) | Average idle time ≥ 30% under typical usage (walking + periodic commands) | Headroom for future features | FreeRTOS runtime stats |
| Error Transparency (UART) | 100% malformed / disallowed commands return structured JSON error | Robust tooling integration | Fuzz test inputs |

### Functional Constraints

| Constraint | Value | Source / Enforcement |
|-----------|-------|----------------------|
| Max Goal | 20000 steps | `MAX_GOAL` constant |
| Min Goal | 100 steps | Coercion of 0 / low values |
| Goal Increment | 100 steps | `STEP_GOAL_ROUNDING` |
| Step Threshold High | 270 (magnitude units) | `STEP_THRESHOLD_HIGH` |
| Step Threshold Low | 235 | `STEP_THRESHOLD_LOW` hysteresis |
| Accelerometer Buffer Length | 20 samples / axis | `BUFFER_SIZE` |
| JSON Response Buffer | 256 bytes | `JSON_RESPONSE_BUFFER_SIZE` |
| UART Baud | 9600 8N1 | Host tool default |
| Command Poll Rate | 10 Hz | `commsTask` delay |
| Display Refresh Rate | 5 Hz | `displayTask` delay |
| Button Scan Period | 20 ms | `buttonTask` delay |
| Switch Scan Period | 100 ms | `switchUpdateTask` delay |
| ADC Poll Period | 30 ms | `goalPollTask` delay |
| New Goal Logic Update | 200 ms | `goalUpdateTask` delay |
| Long Press Threshold | 400 ms (20 * 20 ms) | Implementation constant |
| Task Stack Sizes | 16–256 words (module-defined) | FreeRTOS config |

### Environmental / Platform Constraints

| Aspect | Constraint | Impact |
|--------|-----------|--------|
| MCU Clock | 80 MHz (PLL, 16 MHz crystal) | Timing calculations assume 1 ms tick | 
| RTOS Tick | 1 kHz | Delay granularity 1 ms; long-press derived from this |
| Available RAM | (Tiva TM4C123GH6PM ~32 KB SRAM) | Limits buffer and stack sizing |
| Available Flash | 256 KB | Constrains additional features (e.g., logging) |
| OLED Dimensions | 16 chars x 4 lines | String formatting & truncation logic |
| Power Mode | Always-on (no deep sleep used) | Simplifies timing; potential future optimisation |

### Reliability & Fault Handling

| Scenario | Expected Behaviour |
|----------|--------------------|
| Unknown UART command | Return JSON error; no state mutation |
| Debug-only command in operational mode | Return JSON error; no mutation |
| Buffer overflow attempt (overlong command) | Excess ignored after max length; still parse up to terminator (future enhancement: explicit error) |
| Accelerometer read failure (HAL error) | Skip sample; retain prior averages; no crash |
| ADC read transient zero | Clamped / re-sampled next period; goal not forced to zero |

### Traceability Notes

Each quality maps to implementation artifacts:
- Button responsiveness: `buttonTask` period + queue -> `btnUpdateStateTask`
- Long press: `LONG_PRESS_CYCLES` * 20 ms
- Step accuracy: Threshold constants + averaging buffers
- Display latency: `displayTask` 5 Hz + flash message override logic
- UART round trip: `commsTask` 100 ms cycle (improvable by event-driven UART ISR in future)




