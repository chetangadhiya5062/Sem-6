import matplotlib.pyplot as plt

a = 166
c = 101
m = 2**3
seed = 1  

def lcg(seed, n):
    numbers = []
    x = seed
    for _ in range(n):
        x = (a * x + c) % m
        numbers.append(x)
    return numbers

def scale_to_range(numbers, min_val, max_val):
    return [int(min_val + ((num * (max_val - min_val)) / m)) for num in numbers]

n = 10000
random_numbers = lcg(seed, n)
scaled_numbers = scale_to_range(random_numbers, 1, 101)
scaled_numbers = [x if x <= 100 else 100 for x in scaled_numbers]

plt.hist(scaled_numbers, bins=50, edgecolor='black', align='mid', rwidth=0.9)
plt.xticks(range(1, 101, 5))  
plt.title('Frequency Distribution of LCG-Generated Integers in [1, 100]')
plt.xlabel('Value')
plt.ylabel('Frequency')
plt.grid(True)

plt.show()
