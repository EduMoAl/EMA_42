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


def water_plant(plant_name: str) -> None:
    if (plant_name == str.capitalize(plant_name)):
        print(f"Watering {plant_name}: [OK]")
        return
    raise PlantError(f"Invalid plant name to water: '{plant_name}'")


def test_watering_system(name_list: list[str]) -> None:
    print("Opening watering system")
    try:
        for name in name_list:
            water_plant(name)
    except PlantError as err:
        err.error_message()
        print(f"{err}")
        print(".. ending tests and returning to main")
    finally:
        print("Closing watering system\n")


if __name__ == "__main__":
    print("=== Garden Watering System ===\n")
    list1 = ["Tomato", "Lettuce", "Carrots"]
    print("Testing valid plants...")
    test_watering_system(list1)
    print("Testing invalid plants...")
    list2 = ["Tomato", "lettuce", "carrots"]
    test_watering_system(list2)
    print("Cleanup always happens, even with errors!")
