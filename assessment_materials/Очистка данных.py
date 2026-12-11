import pandas as pd
import glob

student_files = glob.glob('stud*.csv')

df_list = []


for file in student_files:
    data = pd.read_csv(file)
    df_list.append(data)

df = pd.concat(df_list)
