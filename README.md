# OverRide

École 42 security project: exploit ten vulnerable Linux binaries, `level00` to `level09`, on a provided virtual machine. Each binary runs with the rights of the next user. Exploiting it lets us read `/home/users/level<n+1>/.pass`, the password of the next level.

Every level is reverse engineered (Ghidra, objdump), explained in a walkthrough, and solved by a script that replays the exploit end to end.

The school does not expose the VM anymore related to this [subject](en.subject.pdf).

## Levels

| Level | Weakness | Technique |
|---|---|---|
| [level00](./level00/walkthrough.md) | Hardcoded password | Static analysis |
| [level01](./level01/walkthrough.md) | Stack-based buffer overflow ([CWE-121](https://cwe.mitre.org/data/definitions/121.html)) | Return address overwrite, custom shellcode |
| [level02](./level02/walkthrough.md) | Format string ([CWE-134](https://cwe.mitre.org/data/definitions/134.html)) | Password leaked from the stack |
| [level03](./level03/walkthrough.md) | Security through obscurity ([CWE-656](https://cwe.mitre.org/data/definitions/656.html)) | XOR key recovery |
| [level04](./level04/walkthrough.md) | `gets()` ([CWE-242](https://cwe.mitre.org/data/definitions/242.html)) in a `ptrace`-watched child | Shellcode without `execve` (`open`, `sendfile`) |
| [level05](./level05/walkthrough.md) | Format string ([CWE-134](https://cwe.mitre.org/data/definitions/134.html)) | GOT overwrite (`exit`), shellcode in the environment |
| [level06](./level06/walkthrough.md) | Security through obscurity ([CWE-656](https://cwe.mitre.org/data/definitions/656.html)) | Serial generation reimplemented |
| [level07](./level07/walkthrough.md) | Improper array index validation ([CWE-129](https://cwe.mitre.org/data/definitions/129.html)) | Out-of-bounds write, GOT overwrite (`printf`) |
| [level08](./level08/walkthrough.md) | Format string and untrusted search path ([CWE-134](https://cwe.mitre.org/data/definitions/134.html), [CWE-426](https://cwe.mitre.org/data/definitions/426.html)) | Relative `./backups/` path abuse |
| [level09](./level09/walkthrough.md) | Off-by-one ([CWE-193](https://cwe.mitre.org/data/definitions/193.html)) leading to a buffer overflow ([CWE-121](https://cwe.mitre.org/data/definitions/121.html)) | Length field overwrite, then return address overwrite (64-bit) |

Flags are not committed (`.gitignore`): each level's `getflag.sh` writes its own, and the next level reads it as its password.

## Usage

```sh
# Download the ISO, then boot it in a VM and forward port 4242.
./common/iso/download-override-iso.sh ./OverRide.iso

# Solve the levels in order: each one needs the previous flag.
./level00/Ressources/getflag.sh
./level01/Ressources/getflag.sh
# ...

# Explore a level by hand, or decompile its binary.
./level03/Ressources/ssh.sh
./level03/Ressources/decompile.sh
```
