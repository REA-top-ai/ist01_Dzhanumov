import pandas as pd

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


# task 1

april_may_june = df.iloc[-3:]

print(f"task 1 - {april_may_june}")

# task 2

january = df[df.month == "January"]

print(f"task 2 - {january}")

# task 3

march_april = df[(df.month == "April") | (df.month == "March")]

print(f"task 3 - {march_april}")

# task 4

january_february_march = df[df.month.isin(["March", "January", "February"])]

print(f"task 4 - {january_february_march}")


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
df2 = df.loc[[1, 3, 5]]

df3 = df2.reset_index(drop=True)
print(f"task 5 - {df3}")
