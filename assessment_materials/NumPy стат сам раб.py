import numpy as np

calorie_stats = np.genfromtxt("cereal.csv")

calorie_stats_mean = np.mean(calorie_stats)
average_calories = np.average(calorie_stats)

calorie_stats_sorted = np.sort(calorie_stats)
print(calorie_stats_sorted)

nth_percentile = np.percentile(calorie_stats, 4)
print(nth_percentile)


more_calories = np.mean(calorie_stats > 60) * 100
print(more_calories)

calorie_std = np.std(calorie_stats)
