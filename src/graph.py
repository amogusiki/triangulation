import matplotlib.pyplot as plt
import numpy as np

with open("sensors.txt") as f:
    width = float(f.readline())
    height = float(f.readline())

    minX = width
    maxX = 0.0
    minY = height
    maxY = 0.0

    amount = int(f.readline())
    tmax = (width + height)
    t = np.linspace(0, tmax, 2)

    lineX = []
    lineY = []
    line1X = []
    line1Y = []
    line2X = []
    line2Y = []

    for i in range(amount):
        space = str(f.readline())
        lineName = str(f.readline())
        lineX0, lineY0 = map(float, f.readline().split())

        minX = min(minX, lineX0)
        maxX = max(maxX, lineX0)
        minY = min(minY, lineY0)
        maxY = max(maxY, lineY0)

        lineA = float(f.readline())
        lineD = float(f.readline())
        lineX = lineX0 + t*np.cos(lineA)
        lineY = lineY0 + t*np.sin(lineA)

        line1X = lineX0 + t*np.cos(lineA-lineD)
        line1Y = lineY0 + t*np.sin(lineA-lineD)

        line2X = lineX0 + t*np.cos(lineA+lineD)
        line2Y = lineY0 + t*np.sin(lineA+lineD)

        # сенсоры
        plt.scatter(lineX0, lineY0, s=15, marker="o", edgecolors="black", 
                   facecolors="none", label="Sensors" if i == 0 else "")
        plt.text(lineX0, lineY0, lineName.strip())
        
        # измерения
        plt.plot(lineX, lineY, color="black", linestyle="-", linewidth=1,
                label="Measurements" if i == 0 else "")
        
        # границы неопределенности
        plt.plot(line1X, line1Y, color="black", linestyle="--", linewidth=0.5)
        plt.plot(line2X, line2Y, color="black", linestyle="--", linewidth=0.5)

        # область неопределенности
        plt.fill(
            [lineX0, line1X[1], line2X[1]],
            [lineY0, line1Y[1], line2Y[1]],
            color="lightblue",
            alpha=0.5,
            label="Uncertainty area" if i == 0 else ""
        )

pointsX = []
pointsY = []

with open("points.txt") as p:
    for line in p:
        px, py = map(float, line.split())

        minX = min(minX, px)
        maxX = max(maxX, px)
        minY = min(minY, py)
        maxY = max(maxY, py)

        pointsX.append(px)
        pointsY.append(py)
# plt.scatter(pointsX, pointsY, s=15, color="black")

with open("dcoords.txt") as d:
    dx, dy = map(float, d.readline().split())
    coordsX = dx
    coordsY = dy
plt.scatter(coordsX, coordsY, s=20, marker="^", edgecolors="black", 
           facecolors="none", label="Source (Direct Triangulation)")

with open("pcoords.txt") as p:
    px, py = map(float, p.readline().split())
    coordsX = px
    coordsY = py
plt.scatter(coordsX, coordsY, s=20, marker="s", edgecolors="black", 
           facecolors="none", label="Source (Probabilistic Method)")

plt.xlim(maxX-(maxX-minX)*4/3, minX+(maxX-minX)*5/3)
plt.ylim(maxY-(maxY-minY)*4/3, minY+(maxY-minY)*5/3)

# легенда
plt.legend(loc='upper left', fontsize=8, framealpha=0.7)

plt.grid(True, alpha=0.3)
plt.xlabel('X coordinate')
plt.ylabel('Y coordinate')
plt.title('Triangulation Results')

plt.show()