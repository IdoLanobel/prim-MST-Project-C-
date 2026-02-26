#include "Header.h"

// Function to initialize a network by setting all linked list heads and tails to NULL
void NullNetwork(EdgeList net[], int n)
{
	for (int i = 0; i < n; i++)
	{
		net[i].head = NULL;
		net[i].tail = NULL;
	}
}

// Function to add a new edge to an EdgeList in sorted order by neighbor value
void addEdge(EdgeList* list, int neighbor, int price)
{
	EdgeNode* newcomp = (EdgeNode*)malloc(sizeof(EdgeNode));
	newcomp->e.neighbor = neighbor;
	newcomp->e.cost = price;
	newcomp->next = NULL;

	// If the list is empty, set both head and tail to the new node
	if (!list->head)
	{
		list->head = list->tail = newcomp;
		return;
	}

	// Insert at the beginning if neighbor is smaller than the current head
	if (neighbor < list->head->e.neighbor)
	{
		newcomp->next = list->head;
		list->head = newcomp;
		return;
	}

	// Find the correct position to insert the new edge
	EdgeNode* prev = list->head;
	EdgeNode* curr = list->head->next;
	while (curr && curr->e.neighbor < neighbor)
	{
		prev = curr;
		curr = curr->next;
	}

	// Insert between prev and curr
	prev->next = newcomp;
	newcomp->next = curr;

	// If inserted at the end, update tail
	if (!newcomp->next)
		list->tail = newcomp;
}


// Function to build a network (graph) with n nodes and m bidirectional edges
EdgeList* build_net(int n)
{
	if (n <= 0)
	{
		printf("Invalid input.\n");
		exit(0);
	}
	int a, b, price, m;

	EdgeList* net = (EdgeList*)malloc(n * sizeof(EdgeList));
	if (!net)
		exit(1);

	NullNetwork(net, n);
	scanf("%d", &m);

	// Read m edges and add them in both directions
	for (int u = 0; u < m; ++u)
	{
		scanf("%d %d %d", &a, &b, &price);
		// Validate the edge input
		if (a < 0 || a >= n || b < 0 || b >= n || price < 0)
		{
			printf("Invalid input.\n");
			free(net);
			exit(0);
		}

		// Add the edge in both directions (undirected graph)
		addEdge(&net[a], b, price);
		addEdge(&net[b], a, price);
	}
	// Return the constructed network
	return net;
}


// Function to initialize an empty CandidateList by setting head and tail to NULL
void NullCandidate(CandidateList* canlst)
{
	canlst->head = NULL;
	canlst->tail = NULL;
}

/* Function to build the Minimum Spanning Tree ("MST") using Prim’s algorithm
 Input: adjacency list of the graph (net), number of nodes (n)
 Output: array `Prim` where Prim[v] is the parent of v in the MST*/
int* build_prim_tree(EdgeList net[], int n)
{
	// Compute the number of bytes needed for the bit array inT (one bit per node)
	int inT_size = (n + 7) / 8;
	unsigned char* inT = (unsigned char*)malloc(inT_size);
	for (int i = 0; i < inT_size; i++)
		inT[i] = 0; // Initialize all bits to 0 (all nodes are initially outside the tree)

	int* min = (int*)malloc(n * sizeof(int));
	int* Prim = (int*)malloc(n * sizeof(int));
	if (!min || !Prim)
		exit(1);

	// Initialize all min values to infinity, parents to -1
	for (int i = 0; i < n; i++)
	{
		min[i] = INT_MAX;
		Prim[i] = -1;
	}
	// Allocate and initialize the candidate priority queue
	CandidateList* priority = (CandidateList*)malloc(sizeof(CandidateList));
	if (!priority)
		exit(1);
	NullCandidate(priority);

	// Allocate and initialize an array to keep track of candidate node locations
	CandidateNode** location = (CandidateNode**)malloc(n * sizeof(CandidateNode*));
	if (!location)
		exit(1);
	for (int i = 0; i < n; i++)
		location[i] = NULL;

	// Build initial priority queue with all nodes
	BuildPriority(priority, location, n);

	// Start Prim’s algorithm from node 0
	int v0 = 0;
	min[v0] = 0;
	Prim[v0] = -1;

	// Main loop of Prim’s algorithm
	while (priority->head != NULL)
	{
		// Remove the node with the minimum cost from the priority queue
		int u = DeleteMin(priority);
		location[u] = NULL; // Mark node u as no longer in the candidate list

		// If the minimum cost is still infinite, the graph is disconnected
		if (min[u] == INT_MAX)
		{
			printf("No spanning tree available.\n");
			exit(0);
		}
		else
		{
			// Mark node u as included in the	
			inT[u / 8] |= (1 << (u % 8));
		}

		// Update neighbors of u
		EdgeNode* curr = net[u].head;
		while (curr != NULL)
		{
			int v = curr->e.neighbor;
			int cost = curr->e.cost;

			// If v is not in the MST and cost is smaller than previously known
			if (((inT[v / 8] & (1 << (v % 8))) == 0) && cost < min[v])
			{
				min[v] = cost;     // Update min cost for node v
				Prim[v] = u;       // Set u as parent of v in MST
				DecreaseKey(location, v, cost); // Update priority queue
			}
			curr = curr->next;
		}
	}
	free(inT);
	free(min);
	free(priority);
	free(location);

	return Prim;
}


/* Function to build the initial priority list used for Prim's algorithm
 Each node represents a vertex with initially infinite cost (INT_MAX)
 `priority` is a doubly linked list containing all vertices
 `location` stores pointers to each vertex's node for quick access*/
void BuildPriority(CandidateList* priority, CandidateNode** location, int n)
{
	for (int v = 0; v < n; v++)
	{
		CandidateNode* node = (CandidateNode*)malloc(sizeof(CandidateNode));
		// Set the vertex index and initialize minimum cost to INT_MAX
		node->c.computer = v;
		node->c.min = INT_MAX;
		// Initialize node pointers for the doubly linked list
		node->next = NULL;
		node->prev = NULL;
		// If the list is empty, this node becomes both head and tail
		if (priority->tail == NULL)
			priority->head = priority->tail = node;
		else
		{
			// Otherwise, insert the node at the end of the list
			priority->tail->next = node;
			node->prev = priority->tail;
			priority->tail = node;
		}
		// Store a pointer to the node in the location array
		location[v] = node;
	}
}

// Function to remove and return the vertex with the minimum 'min' value
// from the candidate list (used in Prim's algorithm)
int DeleteMin(CandidateList* priority)
{
	// If the list is empty, return -1 to indicate failure
	if (priority->head == NULL)
		return -1;

	// Start from the head of the list and find the node with the smallest 'min' value
	CandidateNode* minNode = priority->head;
	CandidateNode* curr = priority->head->next;
	while (curr != NULL)
	{
		if (minNode->c.min > curr->c.min)
			minNode = curr; // Update the minNode if a smaller value is found
		curr = curr->next;
	}

	// Store the vertex index to return later
	int v = minNode->c.computer;

	// Remove minNode from the doubly linked list
	if (minNode->prev)
		minNode->prev->next = minNode->next;
	else
		priority->head = minNode->next; // If minNode was head, update head

	if (minNode->next)
		minNode->next->prev = minNode->prev;
	else
		priority->tail = minNode->prev; // If minNode was tail, update tail

	// Free the removed node's memory
	free(minNode);

	// Return the vertex index with the minimum value
	return v;
}


// Function to update the min value of a vertex in the candidate list
// Used in Prim’s algorithm when a better edge is found
void DecreaseKey(CandidateNode** loc, int v, int newmin)
{
	// If the node still exists in the priority queue, update its min value
	if (loc[v] != NULL)
		loc[v]->c.min = newmin;
}


/* Function to build a path graph(adjacency list) from a given Prim tree
 Input: tree[] - array where tree[v] = parent of v in MST (Prim's output)
		n - number of nodes
 Output: EdgeList* representing the bidirectional paths of the tree*/
EdgeList* build_paths(int* tree, int n)
{
	int u;

	// Allocate memory for the adjacency list representing the tree paths
	EdgeList* PrimPaths = (EdgeList*)malloc(n * sizeof(EdgeList));
	if (!PrimPaths)
		exit(1);

	// Initialize all adjacency list heads to NULL
	for (int i = 0; i < n; i++)
		PrimPaths[i].head = NULL;

	for (int v = 0; v < n; v++)
	{
		u = tree[v]; // u is the parent of v in the MST

		if (u != -1) // Skip the root (it has no parent)
		{
			// Create an edge from v to u
			EdgeNode* uNodeToV = (EdgeNode*)malloc(sizeof(EdgeNode));
			uNodeToV->e.neighbor = u;
			uNodeToV->e.cost = 0; // Fixed dummy cost
			uNodeToV->next = PrimPaths[v].head;
			PrimPaths[v].head = uNodeToV;

			// Create an edge from u to v
			EdgeNode* vNodeToU = (EdgeNode*)malloc(sizeof(EdgeNode));
			vNodeToU->e.neighbor = v;
			vNodeToU->e.cost = 0; // Fixed dummy cost
			vNodeToU->next = PrimPaths[u].head;
			PrimPaths[u].head = vNodeToU;
		}
	}
	// Return the built adjacency list representing the MST
	return PrimPaths;
}

/* Function to find and print the path between two nodes in the Prim tree
 Inputs:
 - primpaths[]: adjacency list of the MST (as built by build_paths)
 - n: number of nodes
 - first: source node
 - last: destination node*/
void find_and_print_path(EdgeList primpaths[], int n, int first, int last)
{
	// Validate input node indices
	if (first < 0 || first >= n || last < 0 || last >= n)
	{
		printf("Invalid input.\n");
		exit(0);
	}

	// Allocate an array of strings to represent node colors
	// "White" = unvisited, "Gray" = discovered, "Black" = finished
	char** colors = (char**)malloc(n * sizeof(char*));
	if (!colors)
		exit(1);

	// Allocate an array to store parent pointers for path reconstruction
	int* parent = (int*)malloc(n * sizeof(int));
	if (!parent)
		exit(1);

	// Initialize all nodes as unvisited ("White") and no parent (-1)
	for (int v = 0; v < n; v++)
	{
		colors[v] = (char*)malloc(6 * sizeof(char));
		strcpy(colors[v], WHITE);
		parent[v] = -1;
	}

	// Find the path from `first` to `last`
	FindPath(first, colors, n, parent, last, primpaths);

	// Print the path from `first` to `last` using parent array
	PrintPath(last, parent, first);

	// Free dynamically allocated memory
	for (int v = 0; v < n; v++)
		free(colors[v]);
	free(colors);
	free(parent);
}


/* Recursive function to find a path from node `u` to node `last`
 Inputs:
 - u: current node being visited
 - colors: array tracking visitation state of each node ("White", "Gray", "Black")
 - n: total number of nodes
 - parent: array to reconstruct path from `last` to `first`
 - last: target node to reach
 - primpaths: adjacency list representing the tree*/
void FindPath(int u, char** colors, int n, int* parent, int last, EdgeList primpaths[])
{
	// Mark the current node as discovered
	strcpy(colors[u], GRAY);

	// Visit all neighbors of node u
	EdgeNode* curr = primpaths[u].head;
	while (curr != NULL)
	{
		int v = curr->e.neighbor;

		// If neighbor v is unvisited ("White")
		if (strcmp(colors[v], WHITE) == 0)
		{
			parent[v] = u; // Record u as the parent of v

			// If v is the destination, stop recursion early
			if (v == last)
				return;
			else
				// Recursively search from v
				FindPath(v, colors, n, parent, last, primpaths);
		}

		curr = curr->next;
	}

	// Mark node u as fully explored
	strcpy(colors[u], BLACK);
}

/* Recursive function to print the path from `first` to `v` using the parent array
 Inputs:
 - v: current node to print
 - parent: array where parent[v] is the node that discovered v
 - first: the source node (start of the path)*/
void PrintPath(int v, int* parent, int first)
{
	// Base case: if we’ve reached the starting node, print it
	if (v == first)
		printf("%d ", v);
	else
	{
		// Recursively print the path to the parent first
		PrintPath(parent[v], parent, first);

		// Then print the current node
		printf("%d ", v);
	}
}
