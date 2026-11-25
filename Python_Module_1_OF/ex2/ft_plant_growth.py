
class Plant:
    def __init__(self, name: str, height: float, age_num: int) -> None:
        self.name = name
        self.height = height
        self.age_num = age_num

    def show(self) -> None:
        round_height = round(self.height, 1)
        print(f"{self.name}: {round_height}cm, {self.age_num} days old.")

    def grow(self) -> None:
        self.height *= (1 + 0.5*(1 - (self.age_num / (self.age_num + 1))))

    def age(self) -> None:
        self.age_num += 1


if __name__ == "__main__":
    plant = Plant("Rose", 10.0, 10)
    initial_height = plant.height
    print("=== Garden Plant Growth ===")
    plant.show()
    for i in range(7):
        print(f"=== Day {i+1} ===")
        plant.grow()
        plant.age()
        plant.show()
    h_dif = plant.height - initial_height
    print(f"Growth this week: {round(h_dif, 1)}cm")
