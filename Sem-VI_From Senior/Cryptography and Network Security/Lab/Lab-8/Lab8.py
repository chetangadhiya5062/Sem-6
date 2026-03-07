import random
import matplotlib.pyplot as plt
import numpy as np

num_values = 10
values = [random.randint(1, 100) for _ in range(num_values)]
indices = np.arange(1, num_values + 1)

plt.figure(figsize=(8, 5))
plt.bar(indices, values, color='black', alpha=0.7)
plt.plot(indices, values, marker='o', linestyle='--', color='red')

for x, y in zip(indices, values):
    plt.text(x, y + 2, str(y), ha='center', fontsize=10)

plt.xlabel("Index")
plt.ylabel("Random Number")
plt.title("Pseudo-Random Numbers Bar Chart")
plt.xticks(indices)
plt.grid(axis='y', linestyle='--', alpha=0.6)

plt.show()
