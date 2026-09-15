import pandas as pd

mylambda = lambda stroka: stroka[0] + stroka[-1] if len(stroka) > 2 else stroka


get_last_name = lambda x: x.split()[-1]
df = pd.DataFrame()
df["last_name"] = df["name"].apply(get_last_name)

total_earned = lambda row: (
    (row["hours_worked"]- 40) * row["hourly_wage"] * 1.5 + 40 * row["hourly_wage"]
    if row["hours_worked"] > 40
    else row["hours_worked"] * row["hourly_wage"]
)


df['total_earned'] = df.apply(total_earned, axis=1)