from matplotlib import pyplot as plt

# x_values = [0, 1, 2, 3, 4]
# y_values = [0, 1, 4, 9, 16]
# plt.plot(x_values, y_values)
# plt.show()


days = [0, 1, 2, 3, 4, 5, 6]
money_spent = [10, 12, 12, 10, 14, 22, 24]

# plt.plot(days, money_spent)
# plt.show()

# Days of the week:
# days = [0, 1, 2, 3, 4, 5, 6]
# # Your Money:
# money_spent = [10, 12, 12, 10, 14, 22, 24]
# # Your Friend's Money:
money_spent_2 = [11, 14, 15, 15, 22, 21, 12]
# # Plot your money:
# plt.plot(days, money_spent)
# # Plot your friend's money:
# plt.plot(days, money_spent_2)
# # Display the result:
# plt.show()


# не понятные чутка задания но ладно

# plt.plot(
#     days,
#     money_spent,
#     linestyle="--",
#     color="purple",
# )
# plt.plot(days, money_spent_2, color="#82edc9", marker="s")
# plt.show()


# task 2

# x = range(12)
# y = [3000, 3005, 3010, 2900, 2950, 3050, 3000, 3100, 2980, 2980, 2920, 3010]
# plt.plot(x, y)
# plt.axis([0, 12, 2900, 3100])


# #task 3
# plt.xlabel('TIME')
# plt.ylabel('$$$')
# plt.title('My last twelve years of drinking coffee')
# plt.show()


# task 4
months = range(12)
temperature = [36, 36, 39, 52, 61, 72, 77, 75, 68, 57, 48, 48]
flights_to_hawaii = [1200, 1300, 1100, 1450, 850, 750, 400, 450, 400, 860, 990, 1000]

plt.subplot(1,2,1)
plt.plot(months,flights_to_hawaii)
plt.title('First Subplot')

plt.subplot(1,2,2)
plt.plot(temperature,flights_to_hawaii)
plt.title('Second Subplot')

plt.show()