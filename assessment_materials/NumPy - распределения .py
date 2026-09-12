import numpy as np
from matplotlib import pyplot as plt

# commutes = np.array(
#     [20, 30, 50, 40, 24, 26, 27, 27, 30, 50, 20, 34, 15, 18, 17, 35, 37, 38, 43, 45, 47]
# )

# plt.hist(commutes, bins=6, range=(20, 50))
# plt.show()


# task 4

b_data = np.random.normal(6.7, 0.7, size=1000)

f_data = np.random.normal(7.7, 0.3, size=1000)

plt.hist(b_data, bins=30, range=(5, 8.5), histtype="step", label="Brachiosaurus")
plt.hist(f_data, bins=30, range=(5, 8.5), histtype="step", label="Fictionosaurus")
plt.xlabel("Femur Length (ft)")
plt.legend(loc=2)
plt.show()

mystery_dino = 'branh'

mystery_dino_2 = False