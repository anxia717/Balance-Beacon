# Omitted components and dependency boundary

The following components were found in the original archive and are intentionally not redistributed in this public snapshot:

| Component | Reason for omission |
|---|---|
| MM32F327x HAL, CMSIS, startup and device headers | Vendor/platform code; not necessary to show the application-level implementation. |
| `seekfree_libraries`, `seekfree_peripheral` and related board files | The included source headers carry 逐飞科技 copyright and non-commercial-use / permission conditions. They are not copied here. |
| `VCAN_computer.c/.h` | The source carries 山外科技 copyright and use conditions. It is not copied here. |
| `inv_mpu*`, `dmpKey.h`, `dmpmap.h`, `mpu_inv.h` | InvenSense copyright notices refer to a separate `License.txt`, which was not present in the uploaded archive. These files are not copied here. |
| `main.c`, `isr.c`, `isr.h` | The files carry 逐飞科技 copyright notices; they are not redistributed here. |
| `Selfbuild_MPU6050.*`, `Selfbuild_myiic.*` | Held back in this public export because their source headers include embedded author/edit attribution and their MPU6050/DMP integration is entangled with the omitted InvenSense dependency. Keep the originals in the private archive. |
| Keil/IAR project files, debugger settings, build logs, `Objects/`, `Listings/` | IDE/user-specific configuration and generated build artifacts. |
| Pin tables and board mapping headers | Hardware-specific mapping intentionally excluded at the owner's request. |

## External interfaces expected by the published files

The published code references project/platform interfaces that are not included here, including (depending on module):

- `headfile.h`, common MCU types, GPIO/PWM/timer/ADC APIs.
- Camera frame buffers and MT9V03X camera definitions.
- Flash read/write APIs and flash-page constants.
- Board-specific ADC channel, timer/channel, switch, and motor pin mappings.
- Existing motor, encoder, display, and sensor integration functions.

This list describes dependencies, not bundled or endorsed libraries. Obtain and use any vendor SDK/driver separately under its own applicable terms.

## Platform symbols expected by `control.c`

The following symbolic mappings must be supplied by a private board configuration; physical pins and timer/channel assignments are not included here:

- `PLATFORM_MOTOR_PWM_TIMER`
- `PLATFORM_PWM_CH_LEFT_FORWARD`, `PLATFORM_PWM_CH_LEFT_REVERSE`
- `PLATFORM_PWM_CH_RIGHT_FORWARD`, `PLATFORM_PWM_CH_RIGHT_REVERSE`
- `PLATFORM_LEFT_ENCODER_TIMER`, `PLATFORM_RIGHT_ENCODER_TIMER`
- `PLATFORM_LEFT_ENCODER_DIR_PIN`, `PLATFORM_RIGHT_ENCODER_DIR_PIN`
- `PLATFORM_SWITCH_1_PIN`, `PLATFORM_SWITCH_2_PIN`
