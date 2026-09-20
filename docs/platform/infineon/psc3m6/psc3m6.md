# PSC3M6 TF-M specifics
## Default configuration
TF-M is configured by default with the following settings:
| Description                        | Configuration option                   | PSC3M6         |
| ---------------------------------- | -------------------------------------- | -------------- |
| Profile                            | TFM_PROFILE                            | profile_medium |
| Crypto partition                   | TFM_PARTITION_CRYPTO                   | ON             |
| Use Crypto accelerator             | IFX_MBEDTLS_ACCELERATION_ENABLED       | ON             |
| Use Crypto suite                   | IFX_CRYPTOSUITE_ENABLED                | ON             |
| Firmware Update partition          | TFM_PARTITION_FIRMWARE_UPDATE          | OFF            |
| Initial Attestation partition      | TFM_PARTITION_INITIAL_ATTESTATION      | ON             |
| Internal Trusted Storage partition | TFM_PARTITION_INTERNAL_TRUSTED_STORAGE | ON             |
| Platform partition                 | TFM_PARTITION_PLATFORM                 | ON             |
| Protected Storage partition        | TFM_PARTITION_PROTECTED_STORAGE        | ON             |
| Isolation Level                    | TFM_ISOLATION_LEVEL                    | 3              |
| Fault Injection Hardening          | TFM_FIH_PROFILE                        | HIGH           |
| MTB SRF Support                    | IFX_MTB_SRF                            | ON             |

The Infineon Mbed TLS acceleration library version used by PSC3M6 is
`release-v3.100.0`.

Default configuration of TF-M should be run after the Bootloader (MCUBoot) in
secure boot. In case TF-M is run after the Flash Boot without the secure boot,
update BL2_HEADER_SIZE in makefile of secure project:
```makefile
TFM_CONFIGURE_EXT_OPTIONS += -DBL2_HEADER_SIZE=0
```

---
© 2026, Infineon Technologies AG, or an affiliate of Infineon
Technologies AG. All rights reserved.
This software, associated documentation and materials ("Software") is
owned by Infineon Technologies AG or one of its affiliates ("Infineon")
and is protected by and subject to worldwide patent protection, worldwide
copyright laws, and international treaty provisions. Therefore, you may use
this Software only as provided in the license agreement accompanying the
software package from which you obtained this Software. If no license
agreement applies, then any use, reproduction, modification, translation, or
compilation of this Software is prohibited without the express written
permission of Infineon.

Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
Infineon reserves the right to make changes to the Software without notice.
You are responsible for properly designing, programming, and testing the
functionality and safety of your intended application of the Software, as
well as complying with any legal requirements related to its use. Infineon
does not guarantee that the Software will be free from intrusion, data theft
or loss, or other breaches ("Security Breaches"), and Infineon shall have
no liability arising out of any Security Breaches. Unless otherwise
explicitly approved by Infineon, the Software may not be used in any
application where a failure of the Product or any consequences of the use
thereof can reasonably be expected to result in personal injury.
