# Fitness Monitor v2.0 Demonstration & Walk-through

## 1. Purpose
This document scripts a concise, repeatable live demonstration of the Fitness Monitor v2.0 plus a deeper architectural walk‑through. It aligns with the specification and architecture documents to show requirement coverage, behaviour under typical and edge scenarios, and extensibility.

## 2. Demo Operator Checklist (Pre-demo)
| Step | Action | Expected Result |
|------|--------|-----------------|
| 1 | Flash firmware (CMake Build + Program) | Device boots to Steps screen (0 steps) |
| 2 | Open serial console (`fitness-monitor-serial.py` `open COMx`) | Prompt `fm>` displayed |
| 3 | Verify communication (`sendcmd get`) | JSON with status ok, steps 0, goal 1000 |
| 4 | Toggle debug mode (`sendcmd toggleDebugMode`) if required | `currentMode` becomes Test |
| 5 | Reset to clean state (`sendcmd reset`) | steps/timeSinceReset zeroed |
| 6 | Confirm buttons & switch physically accessible | Ready |

## 3. High-Level Storyboard (Audience View)
1. Overview & goals (30s)
2. Hardware inputs & outputs quick tour (30s)
3. Core loop: acquisition → processing → presentation (1m)
4. Live: step detection & distance update (1m)
5. Live: goal adjust & persistence (1m)
6. Live: mode switch (operational vs test) (30s)
7. Live: UART command interactions & error handling (1m)
8. Quality & constraint validation summary (1m)
9. Extensibility example (30s)
Total ≈ 7 minutes

## 4. Architecture Recap (Slide / Diagram References)
Use diagrams from `Architecture.md`:
- Task flowchart: highlight independent timing domains (Acquisition vs Presentation vs Comms)
- Emphasise fine-grained mutex usage; queues for decoupling (accel_queue, button_q, switch_q)
- Latency path: Accelerometer sample → average → queue → logic → steps → display & JSON

## 5. Live Demonstration Script

### 5.1 Step Detection
| Action | Narration | Expected Evidence |
|--------|-----------|-------------------|
| Shake / walk with device | "Sampling at 200Hz, logic every 20ms: step increments <50ms after motion" | OLED steps increment; `get` shows steps++ |

### 5.2 Distance & Speed View
| Press LEFT | "Cycling to Distance screen, 5Hz refresh ensures ≤200ms latency" | Distance screen visible |
| Keep moving | "Average derived metres; speed derived from total/time" | Speed value non-zero |

### 5.3 Goal Adjustment
| Press RIGHT until Set Goal | "Now adjusting new goal from potentiometer via ADC 30ms poll & 200ms logic update" | Preview line updates within 400ms |
| Rotate dial | Explain rounding to 100 | New goal changes step & distance preview |
| Short DOWN press | "Commit goal" | Steps screen returns (or remain if logic) + goal field in JSON updated |

### 5.4 Long Press Reset
| Hold DOWN on Steps screen | "400ms threshold resets steps & distance; flash override message" | OLED 'Reset!' flash + steps back to 0 |

### 5.5 Mode Switch & Debug Commands
| Toggle SW1 | "Switch toggles operational/test; unlocking debug-only commands" | JSON currentMode changes |
| `sendcmd setStepCount 1200` | "Direct injection for testing distance & goal edge cases" | steps = 1200 in JSON |
| `sendcmd setDistance 100` | "Distance sets steps via 10/9 inverse mapping" | steps updated accordingly |

### 5.6 UART Error Handling
| `sendcmd fooBar` | "Unknown command triggers structured error" | `{status:error, message:Unknown command...}` |
| Attempt debug-only in operational | Show NOT IN DEBUG MODE error | Error JSON |

### 5.7 Performance / Constraint Call-outs
| Describe timing | Reference measured latencies (see Section 8) | Audience sees alignment with spec |

## 6. Risk & Mitigation Talking Points
| Risk | Impact | Mitigation |
|------|--------|------------|
| Missed steps at atypical gait | Under-count | Threshold tuning & averaging buffer size configurable |
| UART backlog (future faster rate) | Latency increase | Convert to interrupt-driven ring buffer |
| Memory pressure with new features | Instability | Per-task stack audit & heap usage monitoring |
| Pot jitter causing flicker | Poor UX | 30ms poll + 200ms logic smoothing and rounding |

## 7. Appendix
### 7.1 Command Quick Reference
| Command | Purpose |
|---------|---------|
| get | Snapshot state |
| toggleDebugMode | Toggle test mode |
| toggleDisplaySteps | Steps ↔ Distance |
| toggleUnits | SI ↔ Alternate |
| setGoal N | Set goal N steps |
| toggleDisplayGoal | Steps ↔ Goal screen |
| reset | Reset steps & timer |
| setStepCount N | Set steps (debug) |
| setDistance M | Set distance surrogate (debug) |
---
