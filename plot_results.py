import matplotlib.pyplot as plt

sizes = [7, 8, 9, 100, 500, 1000, 2500, 5000, 10000, 15000, 20000, 30000, 40000]

insertion_times = []
merge_times = []

with open("result.txt", "r", encoding="utf-8") as f:
    for line in f:
        parts = line.strip().split()
        if len(parts) == 2:
            insertion_times.append(float(parts[0]))
            merge_times.append(float(parts[1]))

n_values = sizes[:len(insertion_times)]

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

# Левый график: общий вид
ax1.plot(n_values, insertion_times, marker='o', color='crimson', linewidth=2, label='Прямое включение (Insertion Sort) — O(N²)')
ax1.plot(n_values, merge_times, marker='s', color='royalblue', linewidth=2, label='Слиянием (Merge Sort) — O(N log N)')
ax1.set_title('Сравнение времени сортировки (общий график)', fontsize=12, fontweight='bold')
ax1.set_xlabel('Количество элементов (N)', fontsize=11)
ax1.set_ylabel('Время выполнения (секунды)', fontsize=11)
ax1.grid(True, linestyle='--', alpha=0.7)
ax1.legend()

# Правый график: увеличенная область около нуля (малые N)
ax2.plot(n_values, insertion_times, marker='o', color='crimson', linewidth=2, label='Прямое включение (Insertion Sort)')
ax2.plot(n_values, merge_times, marker='s', color='royalblue', linewidth=2, label='Слиянием (Merge Sort)')

# Ограничиваем масштаб около нуля (N от 0 до 5000, время от 0 до 0.1 сек)
ax2.set_xlim(0, 5200)
ax2.set_ylim(-0.002, 0.1)

ax2.set_title('Увеличенный фрагмент около нуля (N ≤ 5000)', fontsize=12, fontweight='bold')
ax2.set_xlabel('Количество элементов (N)', fontsize=11)
ax2.set_ylabel('Время выполнения (секунды)', fontsize=11)
ax2.grid(True, linestyle='--', alpha=0.7)
ax2.legend()

plt.tight_layout()
plt.savefig("sorting_comparison.png", dpi=300)
plt.show()
