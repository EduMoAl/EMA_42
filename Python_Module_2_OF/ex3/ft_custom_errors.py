#!/usr/bin/env python3


class GardenError(Exception):
    def __init__(self, message: str = "Unknown garden error") -> None:
        super().__init__(message)

    @classmethod
    def error_message(cls) -> None:
        print(f"Caught {cls.__name__}", end=": ")


class PlantError(GardenError):
    def __init__(self, message: str = "Unknown plant error") -> None:
        super().__init__(message)


class WaterError(GardenError):
    def __init__(self, message: str = "Unknown water error") -> None:
        super().__init__(message)


def raise_error(cls: type[GardenError], message: str) -> None:
    raise cls(message)


def catch_error(cls: type[GardenError], message: str) -> None:
    try:
        raise_error(cls, message)
    except cls as err:
        err.error_message()
        print(f"{err}")


def garden_error_catch_all(cls: type[GardenError], message: str) -> None:
    try:
        raise_error(cls, message)
    except GardenError as err:
        GardenError.error_message()
        print(f"{err}")


if __name__ == "__main__":
    print("=== Custom Garden Errors Demo ===\n")
    print("Testing PlantError...")
    catch_error(PlantError, "The tomato plant is wilting!")
    print("\nTesting WaterError...")
    catch_error(WaterError, "Not enough water in the tank!")
    print("\nTesting catching all garden errors...")
    garden_error_catch_all(PlantError, "The tomato plant is wilting!")
    garden_error_catch_all(WaterError, "Not enough water in the tank!")
    print("\nAll custom error types work correctly!")
