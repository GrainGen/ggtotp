# Tests Instructions

## TOTP dependence on beats

- Reference library: [pyotp](https://pyauth.github.io/pyotp/)(See[Github](https://github.com/pyauth/pyotp) for the source code and description, and the version range is declared in `tests/totp/retuirements.txt`)
- Purpose: As an RFC 6238/TOTP reference implementation, cross-checked with C-side CLI, shared libraries or test vectors; only used in the testing phaseand not distributed with the C binary.
- License and Instructions: Check the compliance requirements according to the open source agreement of the corresponding warehouse before use(if it is subsequently released to the outside world, pay attention to distinguishing test dependencies and runtime dependencies).
