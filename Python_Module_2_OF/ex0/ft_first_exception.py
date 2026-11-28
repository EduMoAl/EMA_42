#!/usr/bin/env python3


def input_temperature(temp_str: str) -> int:
    return (int(temp_str))


def test_temperature() -> None:
    print("=== Garden Temperature ===\n")
    try:
        string = "25"
        print(f"Input data is '{string}'")
        value = input_temperature(string)
        print(f"Temperature is now {value}°C\n")
    except Exception as err:
        print("Caught input_temperature error: "
              f"{err}\n")
    try:
        string = "abc"
        print(f"Input data is '{string}'")
        value = input_temperature(string)
        print(f"Temperature is now {value}°C\n")
    except Exception as err:
        print("Caught input_temperature error: "
              f"{err}\n")
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    test_temperature()
