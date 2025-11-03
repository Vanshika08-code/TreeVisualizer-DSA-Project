import json
import matplotlib.pyplot as plt
import networkx as nx

with open("output.json") as f:
    data = json.load(f)

G = nx.DiGraph()
for node in data["nodes"]:
    G.add_node(node["index"], label=node["value"])
    if node["left"] is not None:
        G.add_edge(node["index"], node["left"])
    if node["right"] is not None:
        G.add_edge(node["index"], node["right"])

pos = nx.multipartite_layout(G)
labels = nx.get_node_attributes(G, 'label')
nx.draw(G, pos, labels=labels, with_labels=True, node_color='lightblue', node_size=2000)
plt.show()
