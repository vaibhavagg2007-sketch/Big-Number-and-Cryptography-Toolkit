BIG NUMBER AND CRYPTOGRAPHY TOOLKIT
Vaibhav | HD.SC.U4CSE25023

Double-click Toolkit.exe to start. To rebuild after editing, double-click
Run.bat with GCC installed. Keep all files together. Enter 0 to quit.

DEMO GUIDE
1. Enter 99999999999999999999 and 1. The sum is 100000000000000000000.
   Try -17 and 5. Integer division gives -3 with remainder -2.
   Each operand accepts up to 1000 digits. Products can reach 2000 digits.
2. Try 97 (prime), 91 (7 x 13) and 1 (neither). This separate test
   accepts 0 through 4294967295. It checks possible divisors up to sqrt(n).
3. Enter 65. Encryption gives 2790 and decryption gives 65.
   p=61 and q=53 give n=3233 and phi=60 x 52=3120.
   17 x 2753 = 15 x 3120 + 1. These fixed keys are for learning only.
4. Enter sample.txt and press Enter to skip comparison. Copy the hash
   a430d84680aabd0b. Repeat with sample.txt and enter that hash for MATCH.
   Now repeat with changed.txt and the same hash for MISMATCH.
   Only the first letter differs. FNV-1a detects accidental changes.
   It does not authenticate files or protect against deliberate tampering.

CODE TOUR
main.c       Menu, validation and output
bigint.h/.c  Signed decimal arrays, carry, borrow and long division
prime.h/.c   Trial division and smallest factor
rsa.h/.c     Modular exponentiation by repeated squaring
hash.h/.c    Binary file reading and a 64-bit FNV-1a checksum

Each .h file declares the interface. The matching .c file implements it.
Compile all modules together from this directory with
gcc -std=c11 -Wall -Wextra -O2 main.c bigint.c prime.c rsa.c hash.c -o Toolkit.exe
