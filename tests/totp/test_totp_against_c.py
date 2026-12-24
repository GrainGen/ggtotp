import time
import pyotp


def main() -> None:
    secret = pyotp.random_base32()
    print(f"Secret: {secret}")

    totp = pyotp.TOTP(secret, digits=6, interval=30)
    provisioning_uri = totp.provisioning_uri(
            name="user@example.com",
            issuer_name="MyApp",
    )
    print(f"otpauth URI: {provisioning_uri}")

    code = totp.now()
    print(f"Current TOTP: {code}")

    is_valid = totp.verify(code, valid_window=1)
    print(f"Verify result: {is_valid}")

    remaining = totp.interval - (int(time.time()) % totp.interval)
    print(f"Remaining seconds: {remaining}")


if __name__ == "__main__":
    main()
