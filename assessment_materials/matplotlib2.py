from matplotlib import pyplot as plt

x = range(7)
# straight_line = [0, 1, 2, 3, 4, 5, 6]
# parabola = [0, 1, 4, 9, 16, 25, 36]
# cubic = [0, 1, 8, 27, 64, 125, 216]

# plt.subplot(2, 2, (1, 2))
# plt.plot(x, straight_line)
# plt.subplot(2, 2, 3)
# plt.plot(x, parabola)
# plt.subplot(2, 2, 4)
# plt.plot(x, cubic)
# plt.subplots_adjust(bottom=0.2, hspace=0.35)
# plt.show()


# task 2

# months = range(12)
# hyrule = [63, 65, 68, 70, 72, 72, 73, 74, 71, 70, 68, 64]
# kakariko = [52, 52, 53, 68, 73, 74, 74, 76, 71, 62, 58, 54]
# gerudo = [98, 99, 99, 100, 99, 100, 98, 101, 101, 97, 98, 99]
# plt.plot(months, hyrule, label="hyrule")
# plt.plot(months, kakariko, label="kakariko")
# plt.plot(months, gerudo, label="gerudo")
# plt.legend(loc=6)
# plt.show()


# task 3

# month_names = [
#     "Jan",
#     "Feb",
#     "Mar",
#     "Apr",
#     "May",
#     "Jun",
#     "Jul",
#     "Aug",
#     "Sep",
#     "Oct",
#     "Nov",
#     "Dec",
# ]
# months = range(12)
# conversion = [0.05, 0.08, 0.18, 0.28, 0.4, 0.66, 0.74, 0.78, 0.8, 0.81, 0.85, 0.85]

# fig, ax = plt.subplots()

# ax.set_xlabel("Months")
# ax.set_ylabel("Conversion")
# ax.plot(months, conversion)

# ax.set_xticks(months)
# ax.set_xticklabels(month_names)

# ax.set_yticks([0, 0.25, 0.5, 0.75])
# ax.set_yticklabels(["0%", "25%", "50%", "75%"])

# plt.show()




# task x3 kakoy


# word_length = [8, 11, 12, 11, 13, 12, 9, 9, 7, 9]
# power_generated = [753.9, 768.8, 780.1, 763.7, 788.5, 782, 787.2, 806.4, 806.2, 798.9]
# years = [2000, 2001, 2002, 2003, 2004, 2005, 2006, 2007, 2008, 2009]

# plt.figure()
# plt.plot(years,word_length)
# plt.savefig('win_worl_lengths.png')

# plt.figure(figsize=(7,3))
# plt.plot(years,power_generated)
# plt.savefig('power_generated.png')


# final task

from matplotlib import pyplot as plt

x = [2015, 2016, 2017, 2018, 2019]
y1 = [10, 15, 13, 20, 25]
y2 = [8, 12, 18, 16, 22]

plt.plot(x, y1, color="pink", marker="o", label="y1")
plt.plot(x, y2, color="gray", marker="o", label="y2")

plt.title("Две линии на одном графике")
plt.xlabel("Великолепная ось X")
plt.ylabel("Потрясающая ось Y")

plt.legend(loc="lower right")

plt.show()