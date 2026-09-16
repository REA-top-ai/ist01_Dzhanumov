import pandas as pd

df = pd.DataFrame(
    {
        "Product ID": [1, 2, 3, 4],
        "Product Description": ["3 inch screw", "2 inch nail", "hammer", "screwdriver"],
        "Cost to Manufacture": [0.50, 0.10, 3.00, 2.50],
        "Price": [0.75, 0.25, 5.50, 3.00],
    }
)

df["Sold in bulk?"] = ["Yes", "Yes", "No", "No"]

print(df)

# task 2

df["Tax?"] = "Yes"

print(df)

# task 3  не хватает ТЗ если честно

# task 4

df2 = pd.DataFrame(
    [
        ["JOHN SMITH", "john.smith@gmail.com"],
        ["Jane Doe", "jdoe@yahoo.com"],
        ["joe schmo", "joeschmo@hotmail.com"],
    ],
    columns=["Name", "Email"],
)

df2["LowercaseName"] = df2.Name.apply(str.lower)

print(df2)

