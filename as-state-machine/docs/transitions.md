# AS state machine: transitions

What our code does (C: `as_next` in as_logic.c, C++: `StateMachine::update` in cpp/state_machine.cpp).
Checked against: Formula Student Rules 2027, version 1.1 (T 14.8, Figure 16).

Rows are checked from top to bottom. The first row that matches wins.

| # | From | Condition | To |
|---|------|-----------|----|
| 1 | AS Ready, AS Driving, AS Finished | `res_emergency` OR NOT `ebs_ok` | AS Emergency |
| 2 | AS Off | `asms_on` AND `ebs_armed` AND `ebs_ok` AND `ts_on` AND `mission_selected` | AS Ready |
| 3 | AS Ready | NOT `asms_on` | AS Off |
| 4 | AS Ready | `go` AND time in AS Ready >= 5000 ms | AS Driving |
| 5 | AS Driving | `mission_finished` AND `standstill` | AS Finished |
| 6 | AS Finished | NOT `asms_on` | AS Off |
| 7 | AS Emergency | NOT `asms_on` AND `standstill` | AS Off |
| - | any | nothing above matches | stay in the same state |

## Inputs

| Input | Meaning | CAN bit |
|-------|---------|---------|
| asms_on | Autonomous System Master Switch is on | 0 |
| ebs_armed | Emergency Brake System is armed | 1 |
| ebs_ok | EBS self-check is OK (0 = EBS fault) | 2 |
| res_emergency | Remote emergency stop (1 = pressed) | 3 |
| go | GO signal from the RES | 4 |
| mission_selected | A mission is selected | 5 |
| mission_finished | The mission says it is done | 6 |
| standstill | The car is not moving | 7 |
| ts_on | Tractive system is on | 8 |

## Differences from the rulebook

The code does not do these yet. Ask the lead before changing it.

- AS Ready also needs the brakes engaged. We have no input for that.
- AS Finished also needs the EBS activated. We only check mission finished and standstill.
- Leaving AS Emergency or AS Finished needs the brakes released by hand. We only check the ASMS (and standstill for AS Emergency).
- If the mission is deselected or the TS turns off in AS Ready, the rulebook gives AS Off. Our code stays in AS Ready.
- The car must not move for the first 3 s of AS Driving (T 14.8.5). Our code does not handle that.
