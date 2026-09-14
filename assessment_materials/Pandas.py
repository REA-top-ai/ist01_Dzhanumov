import pandas as pd

df1 = pd.DataFrame(
    {
        "Product ID": [1, 2, 3, 4],
        "Product name": ["t-shirt", "t-shirt", "skirt", "skirt"],
        "Color": ["blue", "green", "red", "balck"],
    }
)

# task 2

df2 = pd.DataFrame(
    [
        [1, "San Diego", 100],
        [2, "Los Angeles", 120],
        [3, "San Francisco", 90],
        [4, "Sacramento", 115],
    ],
    columns=["Store ID", "Location", "Numbers of employess"],
)

# print(df2)


# task 4 - 5 X3

customers = pd.DataFrame({"name": ["rebeca", "thomas", "diane"], "age": [35, 28, 42]})

# print(customers['age'])


# task 5

df = pd.DataFrame(
    [
        ["January", 100, 100, 23, 100],
        ["February", 51, 45, 145, 45],
        ["March", 81, 96, 65, 96],
        ["April", 80, 80, 54, 180],
        ["May", 51, 54, 54, 154],
        ["June", 112, 109, 79, 129],
    ],
    columns=["month", "clinic_east", "clinic_north", "clinic_south", "clinic_west"],
)


clinic_north = df["clinic_north"]


# task 6

clinic_north_south = df[["clinic_north", "clinic_south"]]

# print(clinic_north_south)

# task 7

march = df.iloc[2]