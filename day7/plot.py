import pandas as pd, matplotlib.pyplot as plt
df = pd.read_csv("points.csv")
print(len(df))
plt.scatter(df["x"], df["y"], s=5)
plt.show()