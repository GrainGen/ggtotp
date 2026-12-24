# SHA Family

SHA(Secure Hash Algorithm), is a family of cryptographic hash functions designed by the National Security Agency(NSA) and published by the National Institute of Standards and Technology(NIST).

The core features is: SHA maps input data of arbitrary length to a fixed-length output(called a "hash" of "digest") and has the following properties:

- Deterministic: The same input will always get the same output
- One-wwayness: The original input cannot be deduced from the hash value
- Collision Resistance: It is difficult to find two different inputs that produce the same hash value
- Avalanche Effect: A mall change in the input will result in a completely different output

| Edition | Output Length | Status |
| - | - | - |
| SHA-0 | 160 digits | Deprecated |
| SHA-1 | 160 digits | Unsafe |
| SHA-2 (SHA-256/384/512...) | 224-512 digits | Widely used |
| SHA-3 (Keccak) | Variable | Newest, coexisting with SHA-2 |

```txt
SHA (Hash Functions)
|__ HMAC (Keyed Authentication Message)
    |__ HOTP (Counter-based Dynamic Password)
        |__ TOTP (Time-based One-Time Password)
```

# RFC2104

RFC2104 defines HMAC(Hash-based Message Authentication Code)\
HMAC is a scheme that uses a key + hash function to construct a message authentication code\
It is not bound to SHA, and theoretically any hash can be used, but in practice the most common ones are HMAC-SHA-1, HMAC-SHA256, and HMAC-SHA512

HMAC solves a problem of bare SHA: bare SHA cna only verify integrity and cannot prove that "the message comes from the person holding the key". HMAC achieves keyed integerity authentication by mixing the key into the hash calculation(inner hash + outer hash)

# RFC4226

RFC4226 defines HOTP(HMAC-Based One-Time Password), a counter-based algorithm for generationg short-lived numeric codes used in two-factor authentication.\
Published in December 2005, it's the foundation begind time-based codes(TOTP).\
<https://www.rfc-editor.org/info/rfc4226/> RFC4226 Offical Document

## How HOTP works

The core algorithm of HOTP is:

/]HOTP(K,C) = Truncate(HMAC(K,C))/]

Both hte client and server share a secret key (`K`) and keep a synchronized counter(`C`):

1. Hash: Compute `HMAC-SHA-1(K, C)` using an 8-byte big-endian counter(producing a 20-byte digest).
2. Dynamic truncation: Take the low 4 bits of the last byte as an offset (`0-15`), slice 4 bytes starting there, and mask off the sign bit to get a 31-bit integer.
3. Modulo & pad: Take `value mod 10^d` (typically 6-8 digits; minimum 6) and left-pad with zeros.

Key parameters & operational quirks:

- Secret size: At least 128 bits; 160 bits is recommended.
- Drift & throttling: Counter can get out of sync if a user generates codes without logging in, so servers typically use a look-ahead/resynchronization window plus rate limiting (throttling).
- Lifetime: Unlike time-based codes, and HOTP code stays valid until it's used or the counter moves past it.
- Modern guidance: SHA-1 collision attacks don't break HMAC-SHA-1 the same way the break raw hashed, though NIST SP 800-63B-4(July 2025) only supports OTP-based approaches up to AAL1-AAL2, not AAL3.

# RFC6238

RFC 6238 is a standard document that published by IETF\
The title of RFC 6238 is *TOTP: Time-Based One-Time Password Algorithm*\
<https://www.rfc-editor.org/info/rfc6238/> RFC6238 Offical Document

The core of RFC6238 is: The client and server share a secret key and then use the current time to calculate the ssame one-time verification code.\
There is no need for the server to actively send a verification code to the client, nor for the client to establish real-time communication with the server.

It defined dynamic verification code (TOTP) algorithm, such as:

- Google Authenticator
- Microsoft Authenticator
- Aegis Authenticator

These systems usually use TOTP or compatible implementations.

## How TOTP works

The algorithm defined by RFC6238 can be expressed as:

/]TOTP(K,T) = HOTP(K,T)/]

- K: The secret, which client and service shared.
- T: Counter calculated based on current time.
- HOTP: One-time password algorithm based on HMAC, defined in RFC4226
