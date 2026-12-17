# Balance Beacon — Embedded Smart-Car Project

> A portfolio snapshot of application-level firmware modules developed for an MM32F3277-based smart-car competition project.

## Scope

This repository publishes selected application-level source modules for code review:

- Camera-based image processing and track/centre-line related logic.
- Motor-control integration and speed-feedback handling.
- PID controller implementation and parameter structures.
- Analog sensor sampling/calculation and sensor-normalisation routines.
- MCP41 digital-potentiometer control routines.

The original project was developed and tested on a physical smart-car platform. This public snapshot is intentionally **not a complete, directly buildable firmware project**.

## Hardware and toolchain context

- MCU family: MM32F327x (MM32F3277 target in the original project).
- Language: C.
- Original IDE/toolchain: Keil MDK / IAR project files existed in the private source archive; IDE project files and build outputs are not included here.

## Repository layout

```text
src/
  vision/    Image-processing modules
  control/   Motor-control integration and PID routines
  sensors/   Analog sensing, calibration, and MCP41 routines
docs/        Scope and dependency notes
```

## Build and integration notes

The original firmware depended on a vendor HAL, board-support code, camera drivers, flash drivers, and board-specific pin/peripheral mappings. Those third-party and hardware-specific layers are deliberately omitted from this public snapshot.

Some source files therefore include project-level headers such as `headfile.h` or camera/flash driver headers that are **not** included in this repository. To integrate these modules into another firmware project, provide compatible platform headers and implementations, then define the board-specific symbols documented in the source and in `docs/OMITTED_DEPENDENCIES.md`.

The pin assignments for the MCP41 interface and flash-page addresses are intentionally externalized in this public copy. The original private project should be retained unchanged for reproducibility.

## Attribution and reuse

This repository does not grant a blanket open-source license. The source is published for portfolio review and technical discussion. No permission to redistribute, modify, or use it commercially is granted by this repository. Third-party components are not bundled; see `docs/OMITTED_DEPENDENCIES.md`.

## Verification status

The archive contained an earlier Keil build output, but that is not a fresh build of this reduced public snapshot. Because the vendor SDK and board layer are omitted, this repository should be treated as a source-code portfolio snapshot, not as a reproducible firmware release.
