# sgx_bootstrapping agent guidelines

## Project context

A C++ example of sealing (encrypting) data inside an Intel SGX enclave.
`provision` reads an integer from `stdin` and seals it to `persistence.seal`;
`unseal` recovers and prints it.

- `app/`: untrusted host code (`provision.cpp`, `unseal.cpp`, helper headers)
- `enclave/`: trusted code (`enclave.cpp`), its interface (`enclave.edl`),
  configuration (`enclave.config.xml`) and signing key
- `Makefile`: the only build definition; `README.md`: setup and usage

## Build and checks

Requires the [Intel SGX SDK](https://github.com/intel/linux-sgx), expected at
`/opt/intel/sgxsdk`; for another location,
`source /path/to/sgxsdk/environment`. Hardware mode also needs SGX hardware and
the [SGX driver](https://github.com/intel/linux-sgx-driver).

- `make`: build in simulation mode (`SGX_MODE=SIM`, the default)
- `make SGX_MODE=HW`: build for a real enclave
- `make clean`: remove build outputs
- `echo $RANDOM | ./provision`, then `./unseal`: manual check, from the root

The repository has no tests, linter or CI configuration.

## Pitfalls

- `make run` runs `unseal` before `provision`, so it is expected to fail when
  there is no `persistence.seal` yet.
- The enclave compiles as C++03 without the standard C++ headers of the host;
  the app compiles as C++17.
- The Makefile sets `SGX_PRERELEASE=1`; passing `SGX_DEBUG=1` alone stops with
  an error because the two cannot both be set.
- `enclave_t.*` and `enclave_u.*` are generated from `enclave.edl` by
  `sgx_edger8r`; edit the `.edl`, not the generated files.
- `enclave/enclave_private.pem` is a committed signing key used by the build.
  Do not copy its contents elsewhere or use it to sign production enclaves.

## Maintaining agent instructions

This file is the shared repository guidance. Keep tool-specific instruction
files focused on loading or referring to these guidelines so that assistants
receive consistent instructions.

The full set of AI rules files is:

- `AGENTS.md`
- `CLAUDE.md`
- `GEMINI.md`
- `.github/copilot-instructions.md`
- `.amazonq/rules/project.md`
- `.aider.conf.yml`

Whenever asked to add or update AI rules files, cover the full set.
