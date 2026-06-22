#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <stdio.h>
#include <memory.h>
using namespace std;

using Vertex = int;
using Weight = int;
using LogicTime = int;
using VertexIndex = int;
using Edge = pair<Vertex, Vertex>;
using VertexAndWeight = pair<Vertex, Weight>;
using EdgeAndWeight = pair<Edge, Weight>;
using VertexIndexAndLogicTime = pair<VertexIndex, LogicTime>;

const int INF = 1e9;

class Graph
{
private:
	vector <Vertex> graphVertices;
	vector <EdgeAndWeight> edgesList;
	map <Vertex, vector <VertexAndWeight>> adjacencyList;

	void make_adjacency_list()																	//заполнение списка смежности
	{
		adjacencyList.clear();
		Vertex tempVertex;
		VertexAndWeight tempVertexAndWeight;
		vector <VertexAndWeight> tempAdjacentVertexAndWeight;
		for (int i = 0; i < graphVertices.size(); i++)
		{
			tempVertex = graphVertices[i];
			for (int j = 0; j < edgesList.size(); j++)
			{
				EdgeAndWeight temp = edgesList[j];
				if (tempVertex == temp.first.first)
				{
					tempVertexAndWeight = make_pair(temp.first.second, temp.second);
					tempAdjacentVertexAndWeight.push_back(tempVertexAndWeight);
				};
			}
			adjacencyList[tempVertex] = tempAdjacentVertexAndWeight;
			tempAdjacentVertexAndWeight.clear();
		}
	}

	vector <EdgeAndWeight>::iterator edges_searcher(Vertex theFirstVertex, Vertex theSecondVertex)
	{
		vector <EdgeAndWeight>::iterator edgesSearcherIterator = edgesList.end();
		for (auto it = edgesList.begin(); it != edgesList.end(); it++)
		{
			if ((theFirstVertex == it->first.first) && (theSecondVertex == it->first.second))
			{
				return edgesSearcherIterator = it;
			}
		}
		return edgesSearcherIterator;
	}

public:
	map <Vertex, vector <VertexAndWeight>>::iterator adjacency_list_searcher(Vertex theVertex)
	{
		map <Vertex, vector <VertexAndWeight>>::iterator adjacencyListSearcherIterator = adjacencyList.find(theVertex);
		return adjacencyListSearcherIterator;
	}

	map <Vertex, vector <VertexAndWeight>> get_adjacency_list()
	{
		return adjacencyList;
	};

public:
	Graph() : graphVertices(), edgesList(), adjacencyList()										//конструктор по умолчанию
	{
	}

	Graph(string filename)
	{
		//cout << "\n\t The graph is readen from the file... \n";
		Edge tempEdge;																			//объявление переменных
		Weight tempWeight = 0;
		EdgeAndWeight tempEdgeAndWeight;
		vector<Vertex> tempVertices;
		EdgeAndWeight notRepeatTempEdgeAndWeight;
		ifstream ifs(filename);																	//чтение файла
		if (ifs.is_open())
		{
			while (!ifs.eof())
			{
				ifs >> tempEdge.first >> tempEdge.second >> tempWeight;
				if (tempEdge.first != (-tempEdge.second))
				{
					tempEdgeAndWeight = make_pair(tempEdge, tempWeight);
					tempVertices.push_back(tempEdge.first);										//получение списка вершин
					tempVertices.push_back(tempEdge.second);
				}
				else
				{
					tempEdgeAndWeight = make_pair(tempEdge, tempWeight);
					Vertex  isolatedVertex = tempEdge.first;									//изолированная вершина
					tempVertices.push_back(isolatedVertex);
				}
				if (notRepeatTempEdgeAndWeight != tempEdgeAndWeight)
				{
					edgesList.push_back(tempEdgeAndWeight);										//получение списка ребер с весами
				}
				notRepeatTempEdgeAndWeight = tempEdgeAndWeight;									//проверка на повторный ввод ребра
			}
		}
		ifs.close();
		set<Vertex> tempUniqueVertices(tempVertices.begin(), tempVertices.end());				//получение списка уникальных вершин
		copy(tempUniqueVertices.begin(), tempUniqueVertices.end(), inserter(graphVertices, graphVertices.begin()));
		make_adjacency_list();																	//создание списка смежности
	}

	Graph(Graph& G)																				// конструктор копирования
	{
		graphVertices = G.graphVertices;
		edgesList = G.edgesList;
		adjacencyList = G.adjacencyList;
	}

	void operator=(Graph& G)																	// overloaded = operator
	{
		graphVertices = G.graphVertices;
		edgesList = G.edgesList;
		adjacencyList = G.adjacencyList;
	}

	bool vertex_adding(Vertex theVertex)																//добавление вершины
	{
		vector<Vertex>::iterator noItemIterator = graphVertices.end();
		bool hasBeenCompleted = true;

		if (noItemIterator == find(graphVertices.begin(), graphVertices.end(), theVertex))
		{
			graphVertices.push_back(theVertex);
			sort(graphVertices.begin(), graphVertices.end());
			return hasBeenCompleted;
		}
		else
		{
			return (hasBeenCompleted = false);
		}
	}

	bool edge_adding(Vertex theFirstVertex, Vertex theSecondVertex, Weight theWeight = 0)				//добавление ребра
	{
		Edge tempEdge;
		EdgeAndWeight tempEdgeAndWeight;
		const vector<Vertex>::iterator noItemIterator = graphVertices.end();
		bool hasBeenCompleted = true;

		if (noItemIterator == find(graphVertices.begin(), graphVertices.end(), theFirstVertex))
		{
			return (hasBeenCompleted = false);
		}
		else if (noItemIterator == find(graphVertices.begin(), graphVertices.end(), theSecondVertex))
		{
			return (hasBeenCompleted = false);
		}
		else
		{
			tempEdge.first = theFirstVertex;
			tempEdge.second = theSecondVertex;
			tempEdgeAndWeight = make_pair(tempEdge, theWeight);
			edgesList.push_back(tempEdgeAndWeight);

			make_adjacency_list();
			return hasBeenCompleted;
		}
	}

	bool edge_deleting(Vertex theFirstVertex, Vertex theSecondVertex)									//удаление ребра
	{
		vector <EdgeAndWeight>::iterator edgeEraseIterator = edges_searcher(theFirstVertex, theSecondVertex);
		bool hasBeenCompleted = true;

		if (edgeEraseIterator != edgesList.end())
		{
			edgesList.erase(edgeEraseIterator);
			make_adjacency_list();
			return hasBeenCompleted;
		}
		else
		{
			return (hasBeenCompleted = false);
		}
	}

	bool vertex_deleting(Vertex theVertex)																//удаление вершины
	{
		vector <Vertex>::iterator iteratorOfVertexThatExists = find(graphVertices.begin(), graphVertices.end(), theVertex);
		bool hasBeenCompleted = true;

		if (iteratorOfVertexThatExists != graphVertices.end())
		{
			for (int i = 0; i < graphVertices.size(); i++)
			{
				edge_deleting(theVertex, graphVertices[i]);
			}
			for (int j = 0; j < graphVertices.size(); j++)
			{
				edge_deleting(graphVertices[j], theVertex);
			}
			graphVertices.erase(iteratorOfVertexThatExists);
			make_adjacency_list();
			return hasBeenCompleted;
		}
		else
		{
			return (hasBeenCompleted = false);
		}
	}

	void print()
	{
		cout << endl << endl;
		for (int i = 0; i < graphVertices.size(); i++)
		{
			cout << "Vertex: " << graphVertices[i] << "\t";
		}
		cout << "\n" << endl;
		for (int j = 0; j < edgesList.size(); j++)
		{
			cout << "Edge: (" << edgesList[j].first.first << ")--(" << edgesList[j].first.second << ") has weight " << edgesList[j].second << "\n";
		}
		cout << endl;
		cout << "Adjacency List:\n";
		for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++)
		{
			cout << "Vertex: " << it->first << "\t (";
			for (int k = 0; k < it->second.size(); k++)
			{
				cout << "N" << it->second[k].first << "_W" << it->second[k].second;
				if ((k + 1) < it->second.size())
				{
					cout << ")  (";
				}
			}
			cout << ") \n";
		}
	}

	bool writing_graph_to_file(string filename)													//выводящий список смежности (список ребер в файл)
	{																							//в пригодном для чтения конструктором формате
		ofstream ofs(filename);
		bool hasBeenCompleted = true;

		if (ofs.is_open())
		{
			for (int i = 0; i < edgesList.size(); i++)
			{
				ofs << edgesList[i].first.first << " " << edgesList[i].first.second << " " << edgesList[i].second << endl;
			}
			return hasBeenCompleted;
		}
		else
		{
			return (hasBeenCompleted = false);
		}
		ofs.close();
	}

	vector <Vertex> get_graph_vertices()
	{
		return graphVertices;
	}

	vector <EdgeAndWeight> get_edges_list()
	{
		 return edgesList;
	}

	
private:
	int vocabulary_indexes(Vertex theVertex)
	{
		for (int i = 0; i < graphVertices.size(); i++)
		{
			if (theVertex == graphVertices[i]) return i;
		}		
	}

	Vertex vocabulary_vertices(int vertexIndex)
	{
		return graphVertices[vertexIndex];
	}

public:
	void dfs(Vertex theVertex)
	{
		vector <bool> visitedVerticesIndex;
		for (int i = 0; i < graphVertices.size(); i++)
		{
			visitedVerticesIndex.push_back(false);
		}
		int vertexIndex = vocabulary_indexes(theVertex);
		dfs_implementation(vertexIndex, visitedVerticesIndex);
	}

private:
	void dfs_implementation(Vertex vertexIndex, vector<bool> &visitedVerticesIndex)
	{
		if (visitedVerticesIndex[vertexIndex])
		{
			return;
		}
		else
		{
			visitedVerticesIndex[vertexIndex] = true;
		}
																								//*****************************
																								//*****************************
																								//обработка вершины
																								//*****************************
																								//*****************************
		map <Vertex, vector <VertexAndWeight>>::iterator adjacencyListSearcherIterator = adjacency_list_searcher(vocabulary_vertices(vertexIndex));
		for (int i = 0; i < adjacencyListSearcherIterator->second.size(); i++)
		{
			Vertex tempVertex = adjacencyListSearcherIterator->second[i].first;
			int tempVertexIndex = vocabulary_indexes(tempVertex);
			dfs_implementation(tempVertexIndex, visitedVerticesIndex);
		}
	}
};

//специфические конструкторы для удобства тестирования

//не выполнять некорректные операции, сообщать об ошибках


class Tasks : protected Graph
{
public:
	void outdegree_of_the_vertex(Graph G)
	{
		Vertex theVertex;
		cout << "Enter the vertexname: ";
		cin >> theVertex;
		map <Vertex, vector <VertexAndWeight>>:: iterator outdegreeIterator = G.adjacency_list_searcher(theVertex);
		if (outdegreeIterator->first == -outdegreeIterator->second[0].first)
		{
			cout << "The vertex is isolated.\n";
		}
		else
		{
			cout << "Outdegree of the vertex: " << outdegreeIterator->second.size() << "\n";
		}
	}

	void in_and_out_together_for_the_vertex(Graph G)
	{
		Vertex theVertex;
		cout << "Enter the vertexname: ";
		cin >> theVertex;
		cout << "In and out together: ";
		map <Vertex, vector <VertexAndWeight>>::iterator inAndOutIterator = G.adjacency_list_searcher(theVertex);
		for (vector <VertexAndWeight>::iterator it = inAndOutIterator->second.begin(); it != inAndOutIterator->second.end() ; it++)
		{
			map <Vertex, vector <VertexAndWeight>>::iterator tempIterator = G.adjacency_list_searcher(it->first);
			vector <VertexAndWeight> tempVertexAndWeight = tempIterator->second;
			vector <Vertex> tempAdjacencyVetices;
			for (int i = 0; i < tempVertexAndWeight.size(); i++)
			{
				tempAdjacencyVetices.push_back(tempVertexAndWeight[i].first);
			}
			if (find(tempAdjacencyVetices.begin(), tempAdjacencyVetices.end(), theVertex) == tempAdjacencyVetices.end())
			{
			}
			else
			{
				cout << it->first << " ";
			}
		}
		cout << endl;
	}

	void symmetric_difference(Graph G1, Graph G2)
	{
		vector <Vertex> tempG1 = G1.get_graph_vertices();
		vector <Vertex> tempG2 = G2.get_graph_vertices();
		vector <Vertex> intersectionG1G2;
		for (int i = 0; i < tempG1.size(); i++)
		{
			for (int j = 0; j < tempG2.size(); j++)
			{
				if (tempG1[i] == tempG2[j])
				{
					intersectionG1G2.push_back(tempG1[i]);
				}
			}
		}
		for (int k = 0; k < intersectionG1G2.size(); k++)
		{
			for (vector <Vertex>::iterator itG1 = tempG1.begin(); itG1 != tempG1.end(); itG1++)
			{
				if (intersectionG1G2[k] == *itG1)
				{
					G1.vertex_deleting(*itG1);
				}
			}
			for (vector <Vertex>::iterator itG2 = tempG2.begin(); itG2 != tempG2.end(); itG2++)
			{
				if (intersectionG1G2[k] == *itG2)
				{
					G2.vertex_deleting(*itG2);
				}
			}
		}
		string filename = "intersectionG1G2.txt";
		G1.writing_graph_to_file(filename);
		vector <EdgeAndWeight> tempEdgesList = G2.get_edges_list();
		ofstream addG2Tofile;																	//создаем поток 
		addG2Tofile.open(filename, ios::app);													// открываем файл для записи в конец
		for (int i = 0; i < tempEdgesList.size(); i++)											// сама запись
		{
			addG2Tofile << tempEdgesList[i].first.first << " " << tempEdgesList[i].first.second << " " << tempEdgesList[i].second << endl;
		}
		addG2Tofile.close();																	 // закрываем файл
	}

private:
	int vocabulary_indexes(Vertex theVertex, Graph &G)
	{
		vector <Vertex> tempGraphVertices = G.get_graph_vertices();
		for (int i = 0; i < tempGraphVertices.size(); i++)
		{
			if (theVertex == tempGraphVertices[i]) return i;
		}
	}

	Vertex vocabulary_vertices(int vertexIndex, Graph &G)
	{
		vector <Vertex> tempGraphVertices = G.get_graph_vertices();
		return tempGraphVertices[vertexIndex];
	}

	void dfs_implementation_k1()
	{
		




	}
	
	void dfs_implementation_k2()
	{
		





	}
	
	void dfs_k1()
	{
		






	}

	void dfs_k2()
	{
		





	}
	
	void bubble_sort(vector <VertexIndexAndLogicTime> &vertIndexAndTime, int sizeVertIndexAndTime)
	{
		VertexIndexAndLogicTime tmp;
		for (int i = 0; i < sizeVertIndexAndTime; i++) {
			for (int j = (sizeVertIndexAndTime - 1); j >= (i + 1); j--) {
				if (vertIndexAndTime[j].second < vertIndexAndTime[j - 1].second) {
					tmp = vertIndexAndTime[j];
					vertIndexAndTime[j] = vertIndexAndTime[j - 1];
					vertIndexAndTime[j - 1] = tmp;
				}
			}
		}
	}

private:
	vector < vector<int> > g, gr;
	vector<char> used;
	vector<int> order, component;

	void dfs1(int v) {
		used[v] = true;
		for (size_t i = 0; i < g[v].size(); ++i)
			if (!used[g[v][i]])
				dfs1(g[v][i]);
		order.push_back(v);
	}

	void dfs2(int v) {
		used[v] = true;
		component.push_back(v);
		for (size_t i = 0; i < gr[v].size(); ++i)
			if (!used[gr[v][i]])
				dfs2(gr[v][i]);
	}

public:
	void algorithm_Kosaraju(Graph myG)
	{
			
		vector<Vertex> GVetices = myG.get_graph_vertices();
		vector<EdgeAndWeight> GEdge = myG.get_edges_list();
		int n = GVetices.size();

		vector<int> temp;
		for (int i = 0; i < n; i++)
		{
			g.push_back(temp);
			gr.push_back(temp);
		}

		for (int i = 0; i < GEdge.size(); i++)
		{
			int a, b;
			//... чтение очередного ребра(a, b) ...
			a = vocabulary_indexes(GEdge[i].first.first, myG);
			b = vocabulary_indexes(GEdge[i].first.second, myG);
			g[a].push_back(b);
			gr[b].push_back(a);
		}
			   		 	  	  
		used.assign(n, false);
		for (int i = 0; i < n; ++i)
			if (!used[i])
				dfs1(i);
		used.assign(n, false);
		for (int i = 0; i < n; ++i) {
			int v = order[n - 1 - i];
			if (!used[v]) {
				dfs2(v);
				//... вывод очередной component ...
				cout << "Component: ";
				for (int i = 0; i < component.size(); i++)
				{
					cout << vocabulary_vertices(component[i], myG) << " ";
				}
				cout << "\n";
				component.clear();
			}
		}
	}

private:

public:
	void paths_in_the_graph(int init_node, int fin_node, map<int, vector<int>> &graph, string path)
	{
		path += std::to_string(init_node) + " "; // добавляем в путь текущую ноду

		if (init_node == fin_node)
		{
			//путь найден, печатаем и возвращаемся.        
			std::cout << path << std::endl;
			return;
		}

		if (graph[init_node].empty())
			return; // Это сток графа, путь не найден

		//рекурсивно продолжаем поиск для дочерних нод 
		for (auto subnode : graph[init_node])
		{
			paths_in_the_graph(subnode, fin_node, graph, path);
		}
		return;
	}

	void init_graph(Graph G, map<int, vector<int>> &g)
	{
		map <Vertex, vector <VertexAndWeight>> adjList = G.get_adjacency_list();
		int init, fin;
		for (map <Vertex, vector <VertexAndWeight>>::iterator it = adjList.begin(); it != adjList.end(); it++)
		{
			init = it->first;
			for (int i = 0; i < it->second.size(); i++)
			{
				fin = it->second[i].first;
				g[init].push_back(fin);//добавляем fin в список смежности узла init
			}
		}
	}
};






/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// Boruvka's algorithm to find Minimum Spanning
// Tree of a given connected, undirected and
// weighted graph

// a structure to represent a weighted edge in graph
struct EdgeBoruvka
{
	int src, dest, weight;
};

// a structure to represent a connected, undirected
// and weighted graph as a collection of edges.
struct GraphBoruvka
{
	// V-> Number of vertices, E-> Number of edges
	int V, E;

	// graph is represented as an array of edges.
	// Since the graph is undirected, the edge
	// from src to dest is also edge from dest
	// to src. Both are counted as 1 edge here.
	EdgeBoruvka* edge;
};

// A structure to represent a subset for union-find
struct subset
{
	int parent;
	int rank;
};

// Function prototypes for union-find (These functions are defined
// after boruvkaMST() )
int find(struct subset subsets[], int i);
void Union(struct subset subsets[], int x, int y);

// The main function for MST using Boruvka's algorithm
void boruvkaMST(struct GraphBoruvka* graph)
{
	// Get data of given graph
	int V = graph->V, E = graph->E;
	EdgeBoruvka *edge = graph->edge;

	// Allocate memory for creating V subsets.
	struct subset *subsets = new subset[V];

	// An array to store index of the cheapest edge of
	// subset.  The stored index for indexing array 'edge[]'
	int *cheapest = new int[V];

	// Create V subsets with single elements
	for (int v = 0; v < V; ++v)
	{
		subsets[v].parent = v;
		subsets[v].rank = 0;
		cheapest[v] = -1;
	}

	// Initially there are V different trees.
	// Finally there will be one tree that will be MST
	int numTrees = V;
	int MSTweight = 0;

	// Keep combining components (or sets) until all
	// compnentes are not combined into single MST.
	while (numTrees > 1)
	{
		// Everytime initialize cheapest array
		for (int v = 0; v < V; ++v)
		{
			cheapest[v] = -1;
		}

		// Traverse through all edges and update
		// cheapest of every component
		for (int i = 0; i < E; i++)
		{
			// Find components (or sets) of two corners
			// of current edge
			int set1 = find(subsets, edge[i].src);
			int set2 = find(subsets, edge[i].dest);

			// If two corners of current edge belong to
			// same set, ignore current edge
			if (set1 == set2)
				continue;

			// Else check if current edge is closer to previous
			// cheapest edges of set1 and set2
			else
			{
				if (cheapest[set1] == -1 ||
					edge[cheapest[set1]].weight > edge[i].weight)
					cheapest[set1] = i;

				if (cheapest[set2] == -1 ||
					edge[cheapest[set2]].weight > edge[i].weight)
					cheapest[set2] = i;
			}
		}

		// Consider the above picked cheapest edges and add them
		// to MST
		for (int i = 0; i < V; i++)
		{
			// Check if cheapest for current set exists
			if (cheapest[i] != -1)
			{
				int set1 = find(subsets, edge[cheapest[i]].src);
				int set2 = find(subsets, edge[cheapest[i]].dest);

				if (set1 == set2)
					continue;
				MSTweight += edge[cheapest[i]].weight;
				printf("Edge %d-%d included in MST\n",
					edge[cheapest[i]].src, edge[cheapest[i]].dest);

				// Do a union of set1 and set2 and decrease number
				// of trees
				Union(subsets, set1, set2);
				numTrees--;
			}
		}
	}

	printf("Weight of MST is %d\n", MSTweight);
	return;
}

// Creates a graph with V vertices and E edges
struct GraphBoruvka* createGraph(int V, int E)
{
	GraphBoruvka* graph = new GraphBoruvka;
	graph->V = V;
	graph->E = E;
	graph->edge = new EdgeBoruvka[E];
	return graph;
}

// A utility function to find set of an element i
// (uses path compression technique)
int find(struct subset subsets[], int i)
{
	// find root and make root as parent of i
	// (path compression)
	if (subsets[i].parent != i)
		subsets[i].parent =
		find(subsets, subsets[i].parent);

	return subsets[i].parent;
}

// A function that does union of two sets of x and y
// (uses union by rank)
void Union(struct subset subsets[], int x, int y)
{
	int xroot = find(subsets, x);
	int yroot = find(subsets, y);

	// Attach smaller rank tree under root of high
	// rank tree (Union by Rank)
	if (subsets[xroot].rank < subsets[yroot].rank)
		subsets[xroot].parent = yroot;
	else if (subsets[xroot].rank > subsets[yroot].rank)
		subsets[yroot].parent = xroot;

	// If ranks are same, then make one as root and
	// increment its rank by one
	else
	{
		subsets[yroot].parent = xroot;
		subsets[xroot].rank++;
	}
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


















































































const int MAX_VERTICES = 14;

int NUM_VERTICES = 10;           // число вершин в графе
const int INF_INITY = 10000; // условное число, обозначающее бесконечность

static int f[MAX_VERTICES][MAX_VERTICES];  // f[i][j] - поток, текущий от вершины i к j
static int c[MAX_VERTICES][MAX_VERTICES];  // c[i][j] - максимальная величина потока, способная течь по ребру (i,j)

// набор вспомогательных переменных, используемых функцией FindPath - обхода в ширину
int Flow[MAX_VERTICES];  // Flow - значение потока через данную вершину на данном шаге поиска
int Link[MAX_VERTICES];  // Link[i] хранит номер предыдущей вешины на пути i -> исток
int Queue[MAX_VERTICES]; // очередь
int QP, QC;              // QP - указатель начала очереди и QC - число эл-тов в очереди

// поиск пути, по которому возможно пустить поток алгоритмом обхода графа в ширину
// функция ищет путь из истока в сток, по которому еще можно пустить поток,
// считая вместимость ребера (i,j) равной c[i][j] - f[i][j]

int FindPath(int source, int target) // source - исток, target - сток
{
	QP = 0; QC = 1; Queue[0] = source;
	Link[target] = -1;
	int i;
	int CurVertex;
	memset(Flow, 0, sizeof(int)*NUM_VERTICES);
	Flow[source] = INF_INITY;
	while (Link[target] == -1 && QP < QC)
	{
		CurVertex = Queue[QP];
		for (i = 0; i < NUM_VERTICES; i++)
			if ((c[CurVertex][i] - f[CurVertex][i]) > 0 && Flow[i] == 0)
			{
				Queue[QC] = i; QC++;
				Link[i] = CurVertex;
				if (c[CurVertex][i] - f[CurVertex][i] < Flow[CurVertex])
					Flow[i] = c[CurVertex][i];
				else
					Flow[i] = Flow[CurVertex];
			}
		QP++;

	}

	if (Link[target] == -1) return 0;
	CurVertex = target;
	while (CurVertex != source)
	{
		f[Link[CurVertex]][CurVertex] += Flow[target];
		CurVertex = Link[CurVertex];
	}
	return Flow[target];
}

// основная функция поиска максимального потока
int MaxFlow(int source, int target) // source - исток, target - сток
{
	memset(f, 0, sizeof(int)*MAX_VERTICES*MAX_VERTICES);
	int MaxFlow = 0;
	int AddFlow;
	do
	{
		AddFlow = FindPath(source, target);
		MaxFlow += AddFlow;
	} while (AddFlow > 0);
	return MaxFlow;
}

int ford_fulkerson(Graph G6)
{
	vector<EdgeAndWeight> tempFordFulk = G6.get_edges_list();
	int source, target;
	//scanf("%d", &NUM_VERTICES);
	//NUM_VERTICES = 4;
	//scanf("%d %d", &source, &target);
	source = 3;
	target = 9;
	cout << "&source, &target (" << source << " " << target << ") graph 5 on top\n";
	int i, j;
	for (i = 0; i < NUM_VERTICES; i++)
	{
		for (j = 0; j < NUM_VERTICES; j++)
		{
			for (int k = 0; k < tempFordFulk.size(); k++)
			{//scanf("%d", &c[i][j]);
				if ((i == tempFordFulk[k].first.first) && (j == tempFordFulk[k].first.second))
				{
					c[i][j] = tempFordFulk[k].second;
				}
				//else
				//{
				//	c[i][j] = 0;
				//}
			}
		}
	}
	cout << "Max flow: ";
	printf("%d", MaxFlow(source, target));
	cout << "\n\n\n";
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

class Interface : public Tasks																	//интерфейс
{
private:
	void algorithm_Boruvka(Graph G5)
	{
		// Driver program to test above functions
		
		int V = (G5.get_graph_vertices()).size();  // Number of vertices in graph
		int E = (G5.get_edges_list()).size();  // Number of edges in graph
		vector<EdgeAndWeight> temp = G5.get_edges_list();
		struct GraphBoruvka* graph = createGraph(V, E);

		// add edges
		for (int i = 0; i < E; i++)
		{
			graph->edge[i].src = temp[i].first.first;
			graph->edge[i].dest = temp[i].first.second;
			graph->edge[i].weight = temp[i].second;;
		}
		
		boruvkaMST(graph);

		return ;
	}
	
	int algorithm_Dijkstra(Graph &G5, vector<int> &d, vector<int> &p, int n)
	{
		map <Vertex, vector<VertexAndWeight>> temp = G5.get_adjacency_list();
		vector < vector < pair<int, int> > > gD(n);
		//... чтение графа ...
		//
		//Vertex to VertexIndex
		//с графами, где вершины идут не поп порядку будет возникать ошибка
		//
		for (int i = 0; i < n; i++)
		{
			vector<VertexAndWeight> tempVert = temp.at(i);
			for (int j = 0; j < tempVert.size(); j++)
			{
				gD[i].push_back(tempVert[j]);
			}
			
		}
		//******************************************
		int start = 0; // стартовая вершина
		cout << "Enter starting point (0 to 9): ";
		cin >> start;

		//vector<int> d(n, INF), p(n);
		d[start] = 0;
		vector<char> u(n);
		for (int i = 0; i < n; ++i) {
			int v = -1;
			for (int j = 0; j < n; ++j)
				if (!u[j] && (v == -1 || d[j] < d[v]))
					v = j;
			if (d[v] == INF)
				break;
			u[v] = true;

			for (size_t j = 0; j < gD[v].size(); ++j) {
				int to = gD[v][j].first,
					len = gD[v][j].second;
				if (d[v] + len < d[to]) {
					d[to] = d[v] + len;
					p[to] = v;
				}
			}
		}
		return start;
	}

	void algorithm_Bellman_Ford(Graph G5, int start, vector <int> &Result)
	{
		
		vector<EdgeAndWeight> tempEddges = G5.get_edges_list();

		int n, m;
		m = tempEddges.size();
		n = (G5.get_graph_vertices()).size();

		vector < vector <int> > edges(m, vector<int>(3));
		for (int i = 0; i < m; ++i)
		{
			edges[i][0] = tempEddges[i].first.first;
			edges[i][1] = tempEddges[i].first.second;
			edges[i][2] = tempEddges[i].second;
		}
		
		vector <int> F(n, INF);
		F[start] = 0;
		for (int k = 1; k < n; ++k)
			for (auto & edge : edges)
			{
				int start = edge[0];
				int finish = edge[1];
				int weight = edge[2];
				if (F[start] + weight < F[finish])
					F[finish] = F[start] + weight;
			}
		
		Result = F;
	}































	void add_the_vertex(Graph G)																//добавление вершины
	{
		Vertex theVertex;
		cout << "Enter the vertex: ";															//здесь запрашиваем входные данные
		cin >> theVertex;																		//для передачи в функцию класса Graph
		bool hasBeenCompleted = G.vertex_adding(theVertex);										//и вызываем функцию класса Graph
		if (hasBeenCompleted)
		{
			cout << "Vertex ("<< theVertex <<") added." << endl;
		}
		else
		{
			cout << "Vertex (" << theVertex << ") already exists. Vertex not added." << endl;
		}
	}

	void remove_the_vertex(Graph G)																//удаление вершины
	{
		Vertex theVertex;
		cout << "Enter the vertex: ";
		cin >> theVertex;
		bool hasBeenCompleted = G.vertex_deleting(theVertex);
		if (hasBeenCompleted)
		{
			cout << "The vertex ( " << theVertex << " ) has been deleted." << endl;
		}
		else
		{
			cout << "The vertex ( " << theVertex << " ) does not exist. Vertex not deleted." << endl;
		}
	}

	void add_the_edge(Graph G)																	//добавление ребра
	{
		Vertex theFirstVertex, theSecondVertex, theWeight;
		cout << "Enter the first and second vertex and the weight: ";
		cin >> theFirstVertex >> theSecondVertex >> theWeight;
		bool hasBeenCompleted = G.edge_adding(theFirstVertex, theSecondVertex, theWeight);
		if (hasBeenCompleted)
		{
			cout << "An edge (" << theFirstVertex << "--" << theSecondVertex << " W" << theWeight << ") is added to the edge list." << endl;
		}
		else
		{
			cout << "The first or second vertex has not finded." << endl;
		}
	}

	void remove_the_edge(Graph G)																//удаление ребра
	{
		Vertex theFirstVertex, theSecondVertex;
		cout << "Enter the first and second vertex: ";
		cin >> theFirstVertex >> theSecondVertex;
		bool hasBeenCompleted = G.edge_deleting(theFirstVertex, theSecondVertex);
		if (hasBeenCompleted)
		{
			cout << "The edge (" << theFirstVertex << "--"<< theSecondVertex << ") has been deleted." << endl;
		}
		else
		{
			cout << "The edge (" << theFirstVertex << "--" << theSecondVertex << ") does not exist." << endl;
		}
	}
	
	void view_the_adjacency_list(Graph G)														//просматривать список смежности
	{
		string filename;
		cout << "Enter the filename: ";
		cin >> filename;
		G.print();
		bool hasBeenCompleted = G.writing_graph_to_file(filename);
		if (hasBeenCompleted)
		{
			cout << "\n\t The graph is written to the file... \n";
		}
		else
		{
			cout << "\n\t The graph is not written. \n";
		}
	}

public:
	void calculate(Graph G, Graph G2, Graph G3, Graph G4, Graph G5, Graph G6)
	{
		cout << "\t GRAPH INTERFACE.\n";
		cout << "Select an action:\n";
		cout << "1. Add the vertex \n";
		cout << "2. Remove the vertex \n";
		cout << "3. Add the edge \n";
		cout << "4. Remove the edge \n";
		cout << "5. View adjacency list and write to file \n";
		
		cout << "\n\t TASKS.\n";
		cout << "6. The outdegree of the vertex \n";
		cout << "7. In and out together for the vertex \n";
		cout << "8. The symmetric difference of two sets \n";
		cout << "9. Strongly connected component (Kosaraju\'s algorithm) \n";
		cout << "10. Paths in the graph \n";
		cout << "11. Boruvka's algorithm to find Minimum Spanning Tree \n";
		cout << "12. Finding the shortest paths (Dijkstra's algorithm) \n"; //алгоритм не интерпретирует отсутсвие путей
		cout << "13. Bellman–Ford algorithm \n"; //алгоритм не интерпретирует отсутсвие путей
		cout << "14. Max flow \n";
		cout << "\n";
		cout << "-->";

		int choice;
		cin >> choice;
		cout << "\n";
		cout << "\n";
		if (choice == 1) add_the_vertex(G);
		if (choice == 2) remove_the_vertex(G);
		if (choice == 3) add_the_edge(G);
		if (choice == 4) remove_the_edge(G);
		if (choice == 5) view_the_adjacency_list(G);
		if (choice == 6) outdegree_of_the_vertex(G);
		if (choice == 7) in_and_out_together_for_the_vertex(G);
		if (choice == 8) symmetric_difference(G, G2);
		if (choice == 9) algorithm_Kosaraju(G3);
		if (choice == 10)
		{
			
			map<int, vector<int>> graph;
			init_graph(G4, graph);
			
			
			//спрашиваем о пути
			int start, end;
			std::cout << "Start and end nodes separated by a space  (ex. 0--7 no path): ";
			std::cin >> start >> end;

			//вычисляем и отображаем пути
			std::string path = "-->: ";
			paths_in_the_graph(start, end, graph, path);
			std::cout << "All paths checked." << std::endl;
		}
		if (choice == 11) algorithm_Boruvka(G5);
		if (choice == 12)
		{
			int n, s;
			n = (G5.get_graph_vertices()).size();
			vector<int> d(n, INF), p(n);
			s = algorithm_Dijkstra(G5, d, p, n);
			cout << "Rebuild the path to the vertex. Enter vertex (0 to 9): ";
			int t;
			cin >> t;

			vector<int> path;
			for (int v = t; v != s; v = p[v])
				path.push_back(v);
			path.push_back(s);
			reverse(path.begin(), path.end());



			bool EdgeIsExist = false;
			vector<EdgeAndWeight> temp = G5.get_edges_list();
			for (int i = 0; i < temp.size(); i++)
			{
				if (temp[i].first.first == s && temp[i].first.second == t)
				{
					EdgeIsExist = true;
				}
				//else if(temp[i].first.first == t && temp[i].first.second == s)
				//{
				//	EdgeIsExist = true;
				//}
			}



			if (path.size() == 2 && !EdgeIsExist)
			{
				cout << "No Path! ";
				cout << "\n\n\n";
			}
			else
			{
				cout << "Path: ";
				for (int i = 0; i < path.size(); i++)
				{
					cout << path[i] << " ";
				}
				cout << "\n\n\n";
			}
			
		}

		if (choice == 13) 
		{
			int n = (G5.get_graph_vertices()).size();
			vector <int> Result(n, INF);
			vector <int> Summ(n, 0);

			for (int start = 0; start < (G5.get_graph_vertices()).size(); start++)
			{
				
				algorithm_Bellman_Ford(G5, start, Result);
			
				//cout << "Result (" << start << ") : ";
				for (int i = 0; i < Result.size(); i++)
				{
					//cout << Result[i] << " ";
					Summ[start] += Result[i];
				}
				//cout << "\n\n\n";
			}


			cout << "Vertices the sum of the lengths of the shortest paths from which to the remaining vertices is minimal: \n\n";

			int minPath = 10000;
			int minVert = 0;

			for (int i = 0; i < Summ.size(); i++)
			{
				if (Summ[i] > 0 && Summ[i] < minPath)
				{
					minPath = Summ[i];
					minVert = i;
				}
				//cout << "Vertex (" << i << ") sum of the lengths of the shortest paths is " << Summ[i] << " ! \n";
			}
			
			cout << "Vertex (" << minVert << ") sum of the lengths of the shortest paths is " << minPath << " ! \n";
			cout << "\n\n\n";

			
		}
		
		if(choice == 14)
		{
			ford_fulkerson(G5);
		}


	}
};



























//сгенерировать не менее 4х входных файлов с разными типами графов
//ориентированный невзвешенный
//ориентированный взвешенный
//неориентированный невзвешенный
//неориентированный взвешенный
//
//графы должны содержать:
//не менее 7-10 вершин
//и
//петли
//и
//изолированные вершины
