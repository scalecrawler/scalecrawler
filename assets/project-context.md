# CONTEXT PROMPT – MEC482 L2 Snake Robot ("ScaleCrawler-4"), full project history to date (28 Nov 2026)

You are helping me with my university group project. Read all of this before answering. Treat it as the full state of the project so far. Where I say something is "inconsistent" or "not done", it really is still open.

---

## 1. Course and brief

- **Course:** MEC482 Introduction to Mechatronics, Abu Dhabi University. Instructor: Dr. Claudio Vignola.
- **Me:** Ahmad Eyad Mohammad. Team of 4 students (team "L2").
- **Assignment:** "Engineering Design Challenge – Biomimetic/Bio-inspired Mechatronics Project", 7 weeks, 9 options (land/water/air). We chose **L2 – Snake-inspired modular locomotor**.
- **Purpose of the brief:** the goal is not a machine that *looks* like an animal. It must test whether a nature-inspired mechanism produces a **measurable** engineering behaviour, compared against a baseline.

### L2 option requirements (from the brief)
- Biological strategy: snakes move by a travelling curvature wave plus direction-dependent ground friction.
- Design challenge: a modular articulated robot that uses phase-shifted joint motion **and sensor feedback to follow a commanded direction**.
- Minimum prototype: **≥ 4 actuated body joints**, a low-friction structure with **replaceable contact pads**, a **heading/position sensor**, and electronic control.
- Senior-level analysis: model the travelling-wave joint law **θᵢ(t) = A sin(ωt + iφ) + b**, estimate curvature and speed, and explain why friction anisotropy matters.
- Required measurements: **10 trials per configuration** measuring distance in 60–120 s, speed, heading error and current draw. Compare **two phase offsets or two pad textures**.
- Functional acceptance: repeatable forward travel plus a **commanded left/right turn within a 2 m test area**.
- Stretch goal: directional feedback to correct yaw drift, or comparing several gait families.
- Evidence to include: a joint phase graph and the friction-model assumptions.

### Common requirements (all projects)
- Biomimicry: organism, behaviour, physical principle and the transferred feature, with ≥ 2 credible technical sources.
- Individual concept sheets (one page each, all different, signed).
- ≥ 5 measurable design requirements and ≥ 2 analyses.
- Original CAD: an assembly plus manufacturing drawings with ≥ 3 views, an exploded/assembly reference, ≥ 8 critical dimensions and justified tolerances.
- ≥ 2 distinct student-designed manufactured parts (3D printing etc.). A commercial kit does not qualify.
- **Robotic intelligence:** a microcontroller and ≥ 1 sensor in a real feedback loop. A pre-programmed motion alone is insufficient. **Log the command, the feedback and a performance variable.**
- Experiment: ≥ 2 conditions × ≥ 10 trials. Report mean, standard deviation, a normalised measure and confounders.
- Verification: a power/electrical check, a fit/tolerance check, an e-stop/power-disconnect check and an environment safety test.
- Reproducibility: editable CAD, code, schematic, raw data, analysis scripts, BOM, manufacturing settings and assembly instructions.
- Constraints: **budget AED 800**, low-voltage DC **≤ 12 V**.
- Schedule:
  - W1 concepts
  - W2 selection, ≥ 5 specs, budget (**Hold point H1**: no build before approval)
  - W3 CAD and control architecture
  - W4 manufacture and the first feedback-loop demo (**H2**)
  - W5 integration, alpha prototype and baseline test
  - W6 iteration and change log
  - W7 validation (**H3**: don't modify data)
- Final deliverables:
  - 10-min talk + 5-min Q&A, a live demo and a printed assembly drawing. Each student explains one decision, one calculation and one test result.
  - A **12–18 page report**: title, abstract, roles, ethical AI declaration, literature, requirements, matrix, CAD/control, safety risk register, schematics, BOM/cost, protocol, stats, verification, iteration log and references.
  - A **ZIP** named `BIO_ROBOTICS_Team##_ProjectCode_LastNames.zip` with the folders `01_Concepts / 02_CAD_Drawings / 03_Electronics_Control / 04_Manufacturing / 05_RawData_Analysis / 06_Photos_Videos / 07_AI_Log / 08_Report_Presentation`, plus a 1–3 min uncut demo video.
- AI use is allowed but must be logged in an AI Use Log (tool, date, purpose, prompt, output used, student modifications, verification). Never fabricate data, photos, citations or trial counts.

---

## 2. Week 1 – Individual concepts

### Concept A – "ScaleCrawler-4" (MY concept, `01_Concepts/Concept_Sheet_Ahmad_ScaleCrawler4.docx/.pdf`, dated 31/10/2026)
- **Biology:** corn snake lateral undulation. Hu et al. (2009) found that belly scales give ~2× higher friction sideways than forwards, and this anisotropy turns the side-to-side wave into forward motion.
- **Mechanism:**
  - 5 printed links, 4 vertical-axis (yaw) MG996R servo joints, length ~0.5 m.
  - Serpenoid law θᵢ = A sin(ωt + iφ) + b with A = 30°, f = 0.3 Hz, φ = 60°, b = turning offset.
- **Pads:** replaceable TPU 95A pads with 30° sawtooth teeth (target μ_side/μ_fwd ≈ 2.5). **Baseline = smooth pad** with the same outline and thickness (feature OFF).
- **Sensing and control (concept sheet version):**
  - BNO055 IMU in the head (fused yaw ψ at 100 Hz), ESP32 + PCA9685.
  - PI heading loop b = Kp·e + Ki∫e dt with e = ψ_ref − ψ, b limited to ±15°. A L/R command changes ψ_ref by ±90°.
  - INA226 + 0.01 Ω shunt logs V and I up to ~8 A (an INA219 only reaches 3.2 A). Wi-Fi sends a CSV log (t, ψ_ref, ψ, b, V, I) to a laptop.
- **Power:**
  - 2S Li-ion (6.4–8.4 V) → 5.5 V / 8 A buck for the servos.
  - Separate MP1584 5 V buck for the ESP32.
  - Low-battery stop at 7.0 V.
  - 1000 µF capacitor.
- **Calculation 1 – J1 worst-case torque:**
  - Links of 0.11 kg at r = 0.05/0.15/0.25/0.35 m, μ_n = 0.5.
  - Friction torque τ_f = 0.5·9.81·0.11·0.80 = 0.43 N·m.
  - I = 0.0231 kg·m², α_max = Aω² = 5.17 rad/s² at 0.5 Hz, so Iα = 0.12 N·m.
  - Total 0.55 N·m = 5.6 kg·cm, against the MG996R's ~10.3 kg·cm at 5.5 V → **safety factor ≈ 1.8**.
- **Calculation 2 – speed:**
  - Body wavelength 6 × 0.10 = 0.60 m; projected λ ≈ 0.52 m.
  - No-slip speed v₀ = λf = 0.156 m/s. With slip efficiency η ≈ 0.3, **v ≈ 0.047 m/s** (≈ 43 s for 2 m). With φ = 90°, v ≈ 0.031 m/s.
- **Turning:** b = 10° gives κ = 1.75 m⁻¹, so the turn radius is ≈ 0.57 m.
- **Predicted performance:** 3–5 cm/s, heading error < 10° with feedback, toothed pads faster than smooth ones.
- **Cost: AED 540**
  - 4× MG996R 120, ESP32 35, PCA9685 30, BNO055 110, INA226 25
  - 2×18650 + holder 50, 5.5 V buck 35, MP1584 10, switch/fuse 20
  - servo extension cables 15, filament 50, screws etc. 40
- **Risks:**
  - Weak anisotropy → backup is passive wheels.
  - Servo current spikes may reset the ESP32 → separate bucks.
  - Motor magnetic noise on the IMU → game (gyro-based) mode, mounted away from the servos.
- **Safety:** pinch points, stall current ~2.5 A. Mitigations:
  - kill switch on the head
  - ±45° software limits
  - 7.5 A fuse
  - Wi-Fi stop, plus a stop if the link is lost for 1 s
  - 7.0 V low-battery stop
  - safe charging
- **References:** Hu et al. 2009 PNAS; Hirose & Yamada 2009 IEEE RAM; Transeth et al. 2009 Robotica.

### Alternative concepts (`Alternative_Concepts/`; their sheets have blank name/ID, owner not assigned)
| | A ScaleCrawler-4 | B WheelCord-4 | C Sidewinder-6 |
|---|---|---|---|
| Biology | belly-scale friction | idealised scale friction (Hirose ACM) | rattlesnake sidewinding |
| Joints | 4 yaw, MG996R | 4 yaw, DS3218MG | 3 yaw + 3 pitch, MG996R |
| Contact | TPU sawtooth pads | passive wheels + O-ring tyres | round TPU sleeves, lift-and-place |
| Feedback | IMU heading | IMU + wheel encoder | IMU heading |
| Baseline | smooth pads | wheels off, smooth skids | pitch wave off |
| Predicted speed | ~0.05 m/s | ~0.11 m/s | ~0.08 m/s sideways |
| Cost | AED 540 | AED 660 | AED 620 |

B and C each have a concept sheet (.docx/.pdf), CadQuery CAD (`*_cad.py`, `layout.json`, STEP/STL parts, assemblies) and preview PNGs. `Alternative_Concepts/Fusion_Build_Assembly/` is a Fusion 360 script that builds B or C with revolute joints and animates them.

Checks done on B and C:
- All parts are single valid solids.
- B: no collisions at −45/0/+30/+45°.
- C: no collisions over −60..+60° in 5° steps.

---

## 3. Week 2 – Group design-selection report and presentations

- **Group report:** `Project/L2 Snake Robot.pdf`, "Design Selection for an L2 Snake-Like Modular Robot – a corn-snake-inspired modular mechatronic system". It selected concept A (ScaleCrawler-4 style).
- **Presentations:**
  - `Project/L2 Snake Robot - Presentation.pptx`: 17 slides, "Design Selection".
  - `../L2_Snake_Robot_Interim_Presentation.pptx`: 14 slides, "Interim – design development, not yet physically validated".

### Report content
- Corn snake (*Pantherophis guttatus*), lateral undulation, dry level indoor floor. Climbing, water and autonomous navigation are out of scope.
- Target size from the L2 illustration: ~300 mm long, ~50 mm wide.
- A serial chain of vertical-axis revolute joints. The servo body is fixed to one link and the horn drives the next. A supported pivot carries side loads.
- Gait equation used in the report: θᵢ(t) = β + A sin[2πft − (i−1)φ].
- **Initial gait settings** (starting values, not optimum; begin at 10° during assembly checks): A = 20°, f = 0.25 Hz, φ = 45°, β = 0°, update period 20 ms.
- **Hardware in the report:**
  - MG996R × N, **Arduino Uno R3**, PCA9685 (signal only), printed links (PLA), TPU/rubber pads.
  - Regulated 6 V servo supply (bench supply first) with a common ground. Never power the servos from the Arduino 5 V pin.
- **Engineering checks:**
  - MG996R: 55 g, stall torque 11 kgf·cm = 1.08 N·m at 6 V.
  - T_joint ≈ ΣF·r with a ×2 margin.
  - Stall current 1.4 A per servo, so I ≥ N·I_peak = 8.4 A for 6 servos.
  - Friction μ = F/W and R = μ_side/μ_forward.
- **Literature:**
  1. Hu et al. 2009: directional friction.
  2. Johnson et al. 2011 (CMU modular snake): repeated modules.
  3. Fu & Li 2020: compliance improves stability, so stay on level ground.
  4. Fu, Astley & Li 2022: corn snakes bend vertically and laterally, so model lateral bending first.
  - Plus TowerPro, Arduino and Adafruit documentation.
- **Weighted decision matrices** (score 1–5, S = Σ w·r):
  - Locomotion (CAD fit 30, control simplicity 25, level ground 20, construction 15, biological relevance 10): **lateral undulation 4.55**, concertina 2.85, sidewinding 1.75 (1.85 on the interim slide).
  - Actuator (CAD fit 30, load 25, control simplicity 20, cost 15, mass 10): **MG996R 4.30**, micro servo 3.35 (3.15 on a slide), DC motor + encoder 2.60 (2.65 on a slide).
  - Ground contact (traction 35, CAD fit 25, cost 15, construction 15, replacement 10): **ribbed pads 4.05**, smooth rigid base 3.60, passive wheels 3.55.
  - Sensitivity:
    - With traction 55% and CAD fit 5%, pads score 3.65 and wheels 4.15, so wheels win.
    - If the pad traction score drops to 1, pads score 3.35.
    - → Pads are provisional. Switch to passive wheels if the robot bends without travelling.
- **Validation plan:**
  - Joint clearance.
  - Pad friction pull test, forward vs sideways, 3 repeats.
  - Straight travel over 5 cycles, 3 repeats.
  - Turning with ±β.
  - Electrical load (peak current, voltage dips, resets, heating).
  - Targets: **R > 1.5** and repeatable forward travel over 5 cycles.
- The presentation uses link width/height 28/52 mm, head 137 × 62 × 46 mm, joint range ±45°, "PLA links, TPU 95A pads".

---

## 4. CAD (Week 3) – `Project/02_CAD_Drawings/`

- Parametric **CadQuery 2.8** script `scalecrawler4_cad.py` (Python 3.13) generates the STEP and STL files. I use **Fusion 360**, so I open the STEP files there.
- Assemblies:
  - `ScaleCrawler4_Assembly_straight.step`: all joints at 0°.
  - `ScaleCrawler4_Assembly_wave.step`: θᵢ = 30 sin(40 + 60i)°.
- **Fusion script `ScaleCrawler4_Joints/ScaleCrawler4_Joints.py`:**
  - Imports the parts, makes a rigid group per segment, grounds the head and adds revolute joints J1–J4 with ±45° limits.
  - Options:
    - `WAVE_POSE`
    - `PAD_SET='smooth'` (baseline pads)
    - `ANIMATE` (θᵢ = 30 sin(2π·0.3t − i·60°) + b, 2 cycles)
    - `TRAVEL` (slides forward at the predicted 47 mm/s; illustration only)
    - `STEER_DEG=10`
    - `SAVE_FRAMES` (writes PNGs)
- `Project/frames_to_video.py` turns the saved frames into a GIF and an MP4 (MP4 needs ffmpeg).

### Parts (`parts/*.step` + `*.stl`)
| Part | Qty | Material | Notes |
|---|---|---|---|
| head_shell | 1 | PLA | electronics box + J1 servo bay, switch cutout 19×13, USB slot, 4 pad screw holes; inner space ≈130×57×43 mm |
| head_lid | 1 | PLA | 4× M3 |
| body_link | 3 | PETG | J2–J4 servo bays |
| tail_link | 1 | PETG | no servo |
| scale_pad | 4 | TPU 95A | snap-on + 2 locating pegs, 30° sawtooth, 4.8 mm pitch, 0.5 mm tip land |
| head_pad | 1 | TPU 95A | 4× M2, recessed heads |
| scale_pad_smooth / head_pad_smooth | 4 / 1 | TPU 95A | BASELINE: same outline, lips, pegs; flat bottom; smooth set ≈16 g heavier (~2% of mass), so record mass as a controlled variable |
| mg996r_ref, servo_horn_ref | – | – | reference only, do NOT print |

### Key parameters
- Joint pitch 100 mm, link width 28 mm, link height ~56 mm, M3 pivot, servo ear holes 49.5 × 10 mm.
- Print clearance CLR 0.25 mm/side; peg clearance 0.2 mm.
- Pad pegs at x = −38 and −55 mm (Ø5 × 2.5 mm).
- Clevis: front wall plus a top tongue screwed to the horn and a bottom tongue on the M3 pivot.
- Front wall at x = −26 mm so it clears the neighbouring servo bay at ±45°.
- **Servo values come from TowerPro's official MG996R drawing:** A 42.7, B 40.9, C 37, D 20, E 54, F 26.8 mm; shaft 10.1 mm from the case end. They are in a "MEASURE YOUR OWN SERVO" block:
  - S_L, S_W, S_TOP, S_EAR_Z, S_SHAFT, S_HOLE_X/Y, HORN_ABOVE_SPLINE
  - HORN_GAP = 1.5 mm, filled with M2 washers
- `HORN_HOLE_PCD = None`: the top tongue has no horn holes on purpose. Drill 2 mm through the horn's own holes during assembly.

### Fixes made 12–13 Nov (before printing)
- The joint height now uses the MG996R datasheet height. The old CAD clashed by 2.9 mm.
- The cable slot is on both ear blocks; the cable exits at the shaft end.
- Pads got locating pegs.
- Horn holes are drilled on assembly.

### `check_print_ready.py` (trimesh + CadQuery)
- STLs are watertight, have one body, fit an Ender-3-class bed (220×220×250) and are checked for overhangs.
- Each part is one valid solid.
- No clashes between links, pads, servos and horns from −45° to +45° in 5° steps.
- The designed gaps (horn shim, pivot washer, servo pocket, pegs) are the intended size.
- It **must print "ALL CHECKS PASSED"** after I type in the measured servo values.

### Fit test (`fit_test/fit_test_bay.stl` + `fit_test_clevis.stl` + one scale_pad)
- One real joint made from a body link cut in two, about 2–3 h of printing.
- Check that:
  - the servo drops in and the 4 ear screws fit
  - the cable exits through the slot
  - the clevis sits on the horn with 0–2 M2 washers
  - the joint moves ±45° freely
  - the pad snaps on with the pegs seated
- If anything is tight, change CLR, PEG_CLR or HORN_GAP and re-run.

### Print settings (0.4 mm nozzle)
| Part | Settings | Supports |
|---|---|---|
| Links (PETG) | 0.2 mm layers, 4 walls, 40% gyroid, 240/80 °C | tree supports under the top tongue and the raised bay floor |
| Head shell (PLA) | 0.2 mm, 3 walls, 20% infill | under the J1 bay floor |
| Lid (PLA) | flat, 100% top/bottom | none |
| Pads (TPU 95A) | **teeth down**, 0.15–0.2 mm, 20–25 mm/s, 100% infill, fan 100%, low retraction | none (the 30° ramps print as 60° overhangs) |

Record the slicer settings, print time and filament mass of every part in `04_Manufacturing`.

### Hardware per joint
- M3×6 pan-head pivot screw, self-tapping into a 2.5 mm hole.
- 1 mm M3 nylon washer.
- 4× M2×8 screws through the top tongue into the horn, plus ~3× 0.5 mm M2 washers as shim.
- 4× M3×10 self-tapping screws for the servo ears (2.8 mm holes).

Head: 4× M2×8 + nuts for the head pad, 4× M3×8 for the lid.

### Not modelled yet
- The electronics layout inside the head (battery, bucks, boards, switch body).
- Servo cable routing over the joints with slack for ±45°.

Previews in `previews/`: r_link, r_pad, r_straight and r_wave PNGs.

---

## 5. Electronics/control so far – `03_Electronics_Control/snake_gait/snake_gait.ino`

- Arduino **Uno** sketch using the **Servo.h library directly**: J1 → D3, J2 → D5, J3 → D6, J4 → D9. No PCA9685 in this version.
- Law: θᵢ = A sin(2πft − i·φ) + b for i = 0..3. The minus sign makes the wave travel head → tail.
- Defaults: A = 20°, φ = 60°, f = 0.25 Hz, b = 0; TURN_B = ±10°.
- Soft start: 3 s amplitude ramp. Servos update at 50 Hz. Joints are clamped to ±45°.
- Pulse mapping 500–2500 µs, with per-servo `CENTER[]` (default 90) and `DIR[]` (±1) calibration.
- **Serial commands** (115200 baud):
  - `g` go, `s` stop/centre
  - `l` / `r` / `f` turn left / turn right / forward
  - `aNN` amplitude (0–40), `pNN` phase (0–180), `qN.N` frequency (0.05–1 Hz)
  - `c` centre all servos (for fitting the horns), `?` print settings
- Wiring rules:
  - Servo + goes to a buck set to 5.5–6.0 V, never the Arduino 5 V pin or the raw battery.
  - Common ground with the Arduino.

---

## 6. Open issues / what is NOT done yet

1. **No closed-loop feedback yet.** The sketch is open-loop. The brief requires a heading sensor (IMU, e.g. BNO055) in a real feedback loop: a PI on yaw adjusting b, with commanded L/R turns. It must also log command, feedback and a performance variable (time, ψ_ref, ψ, b, V, I) to CSV.
2. **No current/voltage logging yet** (INA226 planned in the concept). The brief requires current draw.
3. **The controller choice is inconsistent:**
   - concept sheet: ESP32 + PCA9685 + BNO055 + INA226, 2S Li-ion, 5.5 V buck
   - group report: Arduino Uno + PCA9685 + 6 V supply
   - current code: Uno, direct pins, no PCA9685

   This must be settled; an Uno has limited RAM and no Wi-Fi.
4. **The material is inconsistent:** the report and slides say PLA links; the CAD README says PETG links + PLA head. The report says link height 52 mm; the current CAD is ~56 mm.
5. Servo dimensions must be measured with calipers, then `scalecrawler4_cad.py` re-run → `check_print_ready.py` must pass → print the fit test → then the full set.
6. Not done yet:
   - the electronics layout in the head
   - cable routing
   - schematic
   - BOM/purchase
   - manufacturing drawings (≥ 3 views, ≥ 8 dimensions, tolerances)
   - the `04`–`08` folders of the ZIP
   - the AI Use Log
7. Experiments not started:
   - friction pull test (R > 1.5)
   - toothed vs smooth pads (or φ = 60° vs 90°), 10 trials each
   - distance in 60–120 s, speed, heading error, current
   - mean, SD and Δ% vs baseline
   - safety/e-stop checks
8. Hold points: H2 (Week 4) needs a safe actuator + sensor feedback demo.

---

## 7. My preferences
- I use Fusion 360 for CAD and Arduino for firmware. Python (CadQuery, trimesh) generates the geometry.
- Keep answers practical and specific to *this* design. Show units and assumptions in calculations.
- Don't invent measured data, photos or citations. Generated figures must be clearly labelled as AI-assisted; prefer real data and photos.

**Task for you:** [WRITE WHAT YOU WANT NEXT HERE, e.g. "add BNO055 heading PI control and CSV logging to snake_gait.ino", "draft the final report outline", "make the manufacturing drawings list"]
