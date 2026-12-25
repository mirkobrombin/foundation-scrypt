# scrypt

The scrypt function for Foundation programs on Linux: it makes a key of a password, and makes every guess cost
time and memory. The work is done by OpenSSL's libcrypto.

- `Derive` makes a key of a password, a salt and a `Cost`. It takes the most memory that you are ready to spend,
  for a cost that comes with a file may ask for any amount.
- `Usual` returns a cost for passwords that people type in: 128 MiB, and a fraction of a second.
- `Memory` of a cost tells the bytes that it needs.

Use it to read files and formats that ask for scrypt. To keep the passwords of users, use
[password](https://github.com/mirkobrombin/foundation-password), which has Argon2id.

## Use

```
dependency scrypt ^0.1.0 registry foundation
dependency octets ^0.1.0 registry foundation
```

```foundation
import octets
import scrypt

fn keyOf(
    password String,
    salt octets.Octets
) Result<octets.Octets, String> {
    const cost = scrypt.Usual()
    const text = octets.FromText(password)
    scrypt.Derive(text, salt, cost, 32, cost.Memory())
}
```

`python3 main.py` in `gen/` prints the test vectors, which Python makes. One more is from RFC 7914.

## License

MIT OR Apache-2.0.
