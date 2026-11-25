#!/usr/bin/env python3

class Plant:
    def __init__(self, name: str, height: float, age_num: int) -> None:
        self.name = name
        self.height = height
        self.age_num = age_num

    def show(self) -> None:
        print(f"{self.name.capitalize()}: "
              f"{self.height}cm, "
              f"{self.age_num} days old.")

    def grow(self) -> None:
        self.height *= (1 + 0.5*(1 - (self.age_num / (self.age_num + 1))))
        self.height = round(self.height, 1)

    def age(self) -> None:
        self.age_num += 1


class Flower(Plant):
    def __init__(self, name: str, height: float, age_num: int, color: str):
        super().__init__(name, height, age_num)
        self.color = color
        self.bloom_status = False

    def show(self) -> None:
        super().show()
        print(f"Color: {self.color}")
        if (self.bloom_status):
            print(f"{self.name.capitalize()} is blooming beautifully!")
        else:
            print(f"{self.name.capitalize()} has not bloomed yet")

    def bloom(self) -> None:
        self.bloom_status = True
        print(f"[asking the {self.name} to bloom]")


class Tree(Plant):
    def __init__(self, name: str, height: float, age_num: int,
                 trunk_diameter: float):
        super().__init__(name, height, age_num)
        self.trunk_diameter = trunk_diameter

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self.trunk_diameter}cm")

    def produce_shade(self) -> None:
        print(f"[asking the {self.name} to produce shade]")
        print(f"Tree {self.name.capitalize()} "
              f"now produces a shade of "
              f"{self.height}cm long and "
              f"{self.trunk_diameter}cm wide.")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, age_num: int,
                 harvest_season: str):
        super().__init__(name, height, age_num)
        self.harvest_season = harvest_season
        self.nutritional_value = 0

    def show(self) -> None:
        super().show()
        print(f"Harvest season: {self.harvest_season}")
        print(f"Nutritional value: {self.nutritional_value}")

    def grow(self) -> None:
        super().grow()
        self.nutritional_value += 1

    def age(self) -> None:
        super().age()
        self.nutritional_value += 1

    def age_and_grow(self, days: int) -> None:
        print(f"[asking the {self.name} to grow and age for {days} days]")
        for _ in range(days):
            self.age()
            self.grow()


if __name__ == "__main__":
    print("=== Garden Plant Types ===")
    print("=== Flower")
    rose = Flower("rose", 15.0, 10, "red")
    rose.show()
    rose.bloom()
    rose.show()
    print("=== Tree")
    oak = Tree("oak", 200.0, 365, 5.0)
    oak.show()
    oak.produce_shade()
    print("=== Vegetable")
    days = 20
    tomato = Vegetable("tomato", 5.0, 10, "April")
    tomato.show()
    tomato.age_and_grow(days)
    tomato.show()
