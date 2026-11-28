#!/usr/bin/env python3

def garden_operations(operation_number: int) -> None:
    match operation_number:
        case 0:
            int("abc")
        case 1:
            1/0
        case 2:
            open("/non/existent/file")
        case 3:
            "uno" + 2
        case _:
            return


def test_error_types() -> None:
    list_cases = [0, 1, 2, 3, 4]
    print("=== Garden Error Types Demo ===")
    for case in list_cases:
        print(f"Testing operation {case}...")
        try:
            garden_operations(case)
            print("Operation completed successfully")
        except ValueError as err:
            print("Caught ValueError:", end=" ")
            print(f"{err}")
        except ZeroDivisionError as err:
            print("Caught ZeroDivisionError:", end=" ")
            print(f"{err}")
        except FileNotFoundError as err:
            print("Caught FileNotFoundError:", end=" ")
            print(f"{err}")
        except TypeError as err:
            print("Caught TypeError:", end=" ")
            print(f"{err}")
    print("\nAll error types tested successfully!")


if __name__ == "__main__":
    test_error_types()
