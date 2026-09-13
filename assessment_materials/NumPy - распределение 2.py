import numpy as np
from matplotlib import pyplot as plt

avg_sat = 1000
normal_rand = 100
one_above = 1100
one_below = 900

one_std = int(2000 * 0.68)


# task 2

# email = np.random.binomial(500, 0.05, size=10000)
# plt.hist(email)
# # plt.show()

# # task 3

# no_emails = np.mean(email == 0)
# print(no_emails)

# b_test_emails = np.mean(email == int(500 * 0.08))
# print(b_test_emails)


sunflowers = np.genfromtxt("sunflowers.csv")

sunflowers_mean = np.mean(sunflowers)
sunflowers_std = np.std(sunflowers)

plt.hist(
    sunflowers,
    range=(11, 15),
    histtype="step",
    linewidth=2,
    label="observed",
    density=True,
)
plt.legend()
plt.show()


sunflowers_normal = np.random.normal(sunflowers_mean,sunflowers_std,size=5000)

plt.hist(sunflowers_normal,
range=(11, 15), histtype='step', linewidth=2,
label='normal', density=True)
plt.legend()
plt.show()