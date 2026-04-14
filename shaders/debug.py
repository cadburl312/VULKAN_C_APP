import matplotlib.pyplot as plt
import numpy as np
from mpl_toolkits.mplot3d import Axes3D  # needed for 3D

points = np.array([
    [-0.8428588652413734, 0.2270481515170014, 0.9657624243610846],
    [-0.8428570168718496, 0.2270481515170014, 0.9660034123175791],
    [-0.8428639453887034, 0.2270481515170014, 0.9660070001553049],
    [-0.8428666666879808, 0.2270481515170014, 0.9660007731039967],
    [-0.8428823056052102, 0.2270481515170014, 0.9660073616191407],
    [-0.8428588652413734, 0.2270481515170014, 0.9660048313610846]
])

fig = plt.figure()
ax = fig.add_subplot(111, projection='3d')

# Define a list of distinct colors
colors = ['red', 'blue', 'green', 'orange', 'purple', 'cyan']

# Plot each point with its unique color
for i, point in enumerate(points):
    ax.scatter(point[0], point[1], point[2], color=colors[i], s=60)

ax.set_xlabel('X')
ax.set_ylabel('Y')
ax.set_zlabel('Z')

plt.show()