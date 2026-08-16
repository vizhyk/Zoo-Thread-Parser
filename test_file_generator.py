import random

OUTPUT_FILE = "input_5b.txt"

NUM_LINES = 5_000_000_000
BAD_LINES_PERCENT = 0.01


ANIMALS = {
    "Aquatic": {
        "expensive": [
            "Whale",
            "Dolphin",
            "Shark",
        ],
        "cheap": [
            "Goldfish",
            "Tuna",
            "Salmon",
            "Octopus",
            "Crab",
            "Jellyfish",
            "Seahorse",
        ],
    },

    "Terrestrial": {
        "expensive": [
            "Elephant",
            "Lion",
            "Tiger",
        ],
        "cheap": [
            "Zebra",
            "Deer",
            "Rabbit",
            "Fox",
            "Bear",
            "Wolf",
            "Giraffe",
        ],
    },

    "Flying": {
        "expensive": [
            "Eagle",
            "Falcon",
            "Owl",
        ],
        "cheap": [
            "Sparrow",
            "Pigeon",
            "Parrot",
            "Crow",
            "Swan",
            "Seagull",
            "Penguin",
        ],
    },
}


def generate_timestamp():
    return str(random.randint(1_000_000_000, 9_999_999_999))


def generate_animal():

    group = random.choice(list(ANIMALS.keys()))

    category = random.choice([
        "expensive",
        "cheap"
    ])

    animal = random.choice(
        ANIMALS[group][category]
    )

    return group, animal, category == "expensive"


def generate_price(is_expensive):

    if is_expensive:
        return str(random.randint(70_000, 100_000))

    return str(random.randint(1_000, 69_999))


def generate_valid_line():

    timestamp = generate_timestamp()

    group, animal, is_expensive = generate_animal()

    amount = generate_price(is_expensive)

    return (
        f"{timestamp}\t"
        f"{group}\t"
        f"{animal}\t"
        f"{amount}\n"
    )


def generate_bad_line():

    timestamp = generate_timestamp()

    group, animal, is_expensive = generate_animal()

    amount = generate_price(is_expensive)

    error_type = random.randint(1, 9)


    if error_type == 1:

        broken_animal = animal + "_"

        return (
            f"{timestamp}\t"
            f"{group}\t"
            f"{broken_animal}\t"
            f"{amount}\n"
        )


    if error_type == 2:

        broken_animal = animal + ";"

        return (
            f"{timestamp}\t"
            f"{group}\t"
            f"{broken_animal}\t"
            f"{amount}\n"
        )


    if error_type == 3:

        broken_timestamp = (
            timestamp[:5]
            + "_"
            + timestamp[5:]
        )

        return (
            f"{broken_timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{amount}\n"
        )

    if error_type == 4:

        broken_amount = (
            amount[:2]
            + "_"
            + amount[2:]
        )

        return (
            f"{timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{broken_amount}\n"
        )

    if error_type == 5:

        broken_timestamp = timestamp[:-1]

        return (
            f"{broken_timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{amount}\n"
        )


    if error_type == 6:

        broken_timestamp = timestamp + "7"

        return (
            f"{broken_timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{amount}\n"
        )


    if error_type == 7:

        broken_amount = "999"

        return (
            f"{timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{broken_amount}\n"
        )


    if error_type == 8:

        broken_amount = "1000000"

        return (
            f"{timestamp}\t"
            f"{group}\t"
            f"{animal}\t"
            f"{broken_amount}\n"
        )

    if error_type == 9:

        fields = [
            timestamp,
            group,
            animal,
            amount
        ]

        combination = random.randint(0, 7)

        result = fields[0]

        for i in range(3):

            if combination & (1 << i):
                result += fields[i + 1]
            else:
                result += "\t" + fields[i + 1]

        return result + "\n"


def main():

    bad_lines_count = int(
        NUM_LINES * BAD_LINES_PERCENT
    )

    valid_lines_count = (
        NUM_LINES - bad_lines_count
    )

    print(f"Total lines:   {NUM_LINES:,}")
    print(f"Valid lines:   {valid_lines_count:,}")
    print(f"Bad lines:     {bad_lines_count:,}")

    bad_positions = set(
        random.sample(
            range(NUM_LINES),
            bad_lines_count
        )
    )

    with open(
        OUTPUT_FILE,
        "w",
        encoding="utf-8",
        buffering=1024 * 1024
    ) as file:

        for i in range(NUM_LINES):

            if i in bad_positions:
                file.write(generate_bad_line())
            else:
                file.write(generate_valid_line())

            if (i + 1) % 100_000 == 0:
                print(
                    f"Generated {i + 1:,} lines"
                )

    print()
    print("Generation completed.")
    print(f"Output file: {OUTPUT_FILE}")


if __name__ == "__main__":
    main()