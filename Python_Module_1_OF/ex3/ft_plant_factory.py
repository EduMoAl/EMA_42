
class Plant:
    def __init__(self, name: str, height: float, age_num: int) -> None:
        self.name = name
        self.height = height
        self.age_num = age_num

    def show(self) -> None:
        print(f"{self.name}: {self.height}cm, {self.age_num} days old.")

    def grow(self) -> None:
        self.height *= (1 + 0.5*(1 - (self.age_num / (self.age_num + 1))))
        self.height = round(self.height, 1)

    def age(self) -> None:
        self.age_num += 1


if __name__ == "__main__":
    plant1 = Plant("Rose", 25.0, 30)
    plant2 = Plant("Oak", 200.0, 365)
    plant3 = Plant("Cactus", 5.0, 90)
    plant4 = Plant("Sunflower", 80.0, 45)
    plant5 = Plant("Fern", 15.0, 120)
    print("=== Plant Factory Output ===")
    print("Created: ", end="")
    plant1.show()
    print("Created: ", end="")
    plant2.show()
    print("Created: ", end="")
    plant3.show()
    print("Created: ", end="")
    plant4.show()
    print("Created: ", end="")
    plant5.show()
