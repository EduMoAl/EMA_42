
class Plant:
    def __init__(self, name: str, height: float, age_num: int) -> None:
        self.name = name
        if (height >= 0):
            self._height = height
        else:
            self._height = 0
            print(f"{self.name}: Error, height can't be negative")
            print("Using default height: 0")

        if (age_num >= 0):
            self._age_num = age_num
        else:
            self._age_num = 0
            print(f"{self.name}: Error, age can't be negative")
            print("Using default age: 0")

    def set_height(self, new_height: float) -> None:
        if (new_height >= 0):
            self._height = new_height
        else:
            print(f"{self.name}: Error, height can't be negative")
            print("Height update rejected")

    def set_age(self, new_age: int) -> None:
        if (new_age >= 0):
            self._age_num = new_age
        else:
            print(f"{self.name}: Error, age can't be negative")
            print("Age update rejected")

    def get_height(self) -> float:
        return (self._height)

    def get_age(self) -> int:
        return (self._age_num)

    def show(self) -> None:
        print(f"{self.name}: {self._height}cm, {self._age_num} days old")

    def grow(self) -> None:
        self._height *= (1 + 0.5*(1 - (self._age_num / (self._age_num + 1))))
        self._height = round(self._height, 1)

    def age(self) -> None:
        self._age_num += 1


if __name__ == "__main__":
    plant = Plant("Rose", 15.0, 10)
    print("=== Garden Security System ===\n")
    print("Plant created:", end=" ")
    plant.show()

    plant.set_height(25.0)
    plant.set_age(30)

    print(f"Height updated: {plant.get_height()}cm")
    print(f"Age updated: {plant.get_age()} days\n")

    plant.set_height(-1)
    plant.set_age(-1)
    print()

    print("Current state:", end=" ")
    plant.show()
