Blood Bank Management System (C)

Features:
- Donor registration using a linked list
- Inventory tracking for 8 blood groups
- Donate and issue blood
- Search, update, delete donors
- Save/load binary data (`donors.bin`)

Build:

Windows (MinGW or WSL):

    gcc -std=c11 -Wall -Wextra -o bloodbank main.c blood_bank.c

Or use the Makefile on Unix/WSL:

    make

Run:

    ./bloodbank

Data is persisted to `donors.bin` in the program directory when you choose "Save & Exit".

Notes:
- This is a simple educational implementation using C data structures (linked list + array).
- Improve validation and concurrency for production use.
