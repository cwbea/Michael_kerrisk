| Case | Call                         | Real UID | Effective UID | Saved UID |    FSUID |
| ---- | ---------------------------- | -------: | ------------: | --------: | -------: |
| a    | `setuid(2000);`              | **2000** |      **2000** |  **2000** | **2000** |
| b    | `setreuid(-1, 2000);`        | **1000** |      **2000** |  **2000** | **2000** |
| c    | `seteuid(2000);`             | **1000** |      **2000** |     **0** | **2000** |
| d    | `setfsuid(2000);`            | **1000** |         **0** |     **0** | **2000** |
| e    | `setresuid(-1, 2000, 3000);` | **1000** |      **2000** |  **3000** | **2000** |

Quick notes:

(a) With root privileges, setuid() sets all three (real, effective, saved) to the given UID.

(b) setreuid(-1, e) sets effective to e and (on Linux) also sets saved to the new effective UID; real stays unchanged.

(c) seteuid(e) changes only effective; saved is unchanged.

(d) setfsuid(f) changes only the FSUID (used for file permission checks); the others stay the same.

(e) setresuid(r, e, s) sets whichever are not -1; here real stays 1000, effective→2000, saved→3000.
    FSUID follows the new effective.
