"""Prints keys that Python makes with scrypt, for random inputs.

A line has the password and the salt in hexadecimal, with `-` for none, then
how often the rounds double, the size, the repeats and the key.
"""

import hashlib
import random

random.seed(5)
for at in range(60):
    password = random.randbytes(random.choice([0, 1, 8, 20, 64, 65, 200]))
    salt = random.randbytes(random.choice([0, 8, 16, 32, 70]))
    n, r, p, size = random.randint(1, 12), random.choice([1, 2, 8, 9]), random.randint(1, 4), random.randint(1, 100)
    key = hashlib.scrypt(password, salt=salt, n=2**n, r=r, p=p, dklen=size, maxmem=2**28)
    print(password.hex() or "-", salt.hex() or "-", n, r, p, key.hex())
