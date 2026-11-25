#!/usr/bin/env python3

class Plant:
    class Data:
        def __init__(self) -> None:
            self._grow = 0
            self._age = 0
            self._show = 0

        def add_grow(self) -> None:
            self._grow += 1

        def add_age(self) -> None:
            self._age += 1

        def add_show(self) -> None:
            self._show += 1

        def display(self) -> None:
            print(f"Stats: {self._grow} grow, "
                  f"{self._age} age, "
                  f"{self._show} show")

    def __init__(self, name: str, height: float, age_num: int) -> None:
        self.name = name
        self.height = height
        self.age_num = age_num
        self._class_data = self.Data()

    def show(self) -> None:
        print(f"{self.name.capitalize()}: "
              f"{self.height}cm, "
              f"{self.age_num} days old.")
        self._class_data.add_show()

    def grow(self) -> None:
        self.height *= (1 + 0.5*(1 - (self.age_num / (self.age_num + 1))))
        self.height = round(self.height, 1)
        self._class_data.add_grow()

    def age(self) -> None:
        self.age_num += 1
        self._class_data.add_age()

    def show_data(self) -> None:
        self._class_data.display()

    @staticmethod
    def older_than_year(age: int) -> bool:
        if (age > 365):
            return (True)
        return (False)

    @classmethod
    def anonymous_plant(cls) -> "Plant":
        return cls("Unknown plant", 0.0, 0)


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


class Seed(Flower):
    def __init__(self, name: str, height: float, age_num: int, color: str):
        super().__init__(name, height, age_num, color)
        self.n_seeds = 0

    def show(self) -> None:
        super().show()
        print(f"Seeds: {self.n_seeds}")

    def bloom(self) -> None:
        super().bloom()
        self.n_seeds = 42


class Tree(Plant):

    class Data(Plant.Data):
        def __init__(self) -> None:
            super().__init__()
            self._shade = 0

        def add_shade(self) -> None:
            self._shade += 1

        def display(self) -> None:
            super().display()
            print(f"{self._shade} shade")

    _class_data: Data

    def __init__(self, name: str, height: float,
                 age_num: int, trunk_diameter: float):
        super().__init__(name, height, age_num)
        self.trunk_diameter = trunk_diameter

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self.trunk_diameter}cm")

    def produce_shade(self) -> None:
        print(f"Tree {self.name.capitalize()} "
              f"now produces a shade of "
              f"{self.height}cm long and "
              f"{self.trunk_diameter}cm wide.")
        self._class_data.add_shade()


class Vegetable(Plant):
    def __init__(self, name: str, height: float,
                 age_num: int, harvest_season: str):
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
        for _ in range(days):
            self.age()
            self.grow()


def show_stats(plant: Plant) -> None:
    print(f"[statistics for {plant.name.capitalize()}]")
    plant.show_data()


if __name__ == "__main__":
    rose = Flower("rose", 15.0, 10, "red")
    oak = Tree("oak", 200.0, 365, 5.0)
    sun_seed = Seed("Sunflower", 80.0, 45, "yellow")
    anony = Plant.anonymous_plant()
    print("=== Garden statistics ===")
    print("=== Check year-old")

    print("Is 30 days more than a year? ->", end=" ")
    if (Plant.older_than_year(30)):
        print("True")
    else:
        print("False")

    print("Is 400 days more than a year? ->", end=" ")
    if (Plant.older_than_year(400)):
        print("True")
    else:
        print("False")

    print("=== Flower")
    rose.show()
    show_stats(rose)
    print("[asking the rose to grow and bloom]")
    rose.grow()
    rose.bloom()
    rose.show()
    show_stats(rose)

    print("=== Tree")
    oak.show()
    show_stats(oak)
    print(f"[asking the {oak.name} to produce shade]")
    oak.produce_shade()
    show_stats(oak)

    print("=== Seed")
    sun_seed.show()
    print("[make sunflower grow, age and bloom]")
    sun_seed.grow()
    sun_seed.age()
    sun_seed.bloom()
    sun_seed.show()
    show_stats(sun_seed)

    print("=== Anonymous")
    anony.show()
    show_stats(anony)
