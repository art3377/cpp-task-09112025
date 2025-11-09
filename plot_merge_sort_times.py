import matplotlib.pyplot as plt
import csv

sizes, random_times, reverse_times, sorted_times = [], [], [], []

with open('merge_sort_times.csv', newline='') as csvfile:
    reader = csv.DictReader(csvfile)
    for row in reader:
        sizes.append(int(row['size']))
        random_times.append(float(row['random']))
        reverse_times.append(float(row['reverse_sorted']))
        sorted_times.append(float(row['sorted']))

plt.plot(sizes, random_times, marker='o', label='Random arrays')
plt.plot(sizes, reverse_times, marker='o', label='Reverse-sorted arrays')
plt.plot(sizes, sorted_times, marker='o', label='Sorted arrays')
plt.xlabel('Array size (number of elements)')
plt.ylabel('Time (ms)')
plt.title('Merge Sort Execution Time')
plt.legend()
plt.grid(True)
plt.show()