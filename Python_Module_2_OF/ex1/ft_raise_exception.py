#!/usr/bin/env python3

def input_temperature(temp_str: str) -> int:
    value = int(temp_str)
    if value < 0:
        raise ValueError(f"{value}°C"
                         " is too cold for plants (min 0°C)")
    if value > 40:
        raise ValueError(f"{value}°C"
                         " is too hot for plants (max 40°C)")
    return (value)


def aux_test_temperature(string: str) -> None:
    try:
        print(f"Input data is '{string}'")
        value = input_temperature(string)
        print(f"Temperature is now {value}°C\n")
    except Exception as err:
        print("Caught input_temperature error: "
              f"{err}\n")


def test_temperature() -> None:
    print("=== Garden Temperature Checker ===\n")
    list_cases = ["25", "abc", "100", "-50"]
    for case in list_cases:
        aux_test_temperature(case)
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    test_temperature()
