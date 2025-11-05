all: mindmap

mindmap: src/document/MindMap.cpp src/objects/BranchNode.cpp src/objects/LeafNode.cpp
	g++ main.cpp src/document/MindMap.cpp src/objects/BranchNode.cpp src/objects/LeafNode.cpp -o mindmap -g

clean:
	rm -f mindmap