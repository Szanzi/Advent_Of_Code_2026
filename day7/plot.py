import pandas as pd, matplotlib.pyplot as plt
df = pd.read_csv("terminals.csv")
plt.scatter(df["x"], df["y"], s=5)
plt.show()