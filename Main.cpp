#include "TheGraph.h"
using namespace std;
void checking_basic_graph_functions();
void draw_graph();

int main()
{

	string graph_1 = "graph_1.txt";
	string graph_2 = "graph_2.txt";
	string graph_3 = "graph_3.txt";
	string graph_4 = "graph_4.txt";
	string graph_5 = "graph_5.txt";
	string graph_6 = "graph_6.txt";
	Graph Gr_1(graph_1);
	Graph Gr_2(graph_2);
	Graph Gr_3(graph_3); //ориентированный граф для подсчета сильно связных компонент
	Graph Gr_4(graph_4);
	Graph Gr_5(graph_5);
	Graph Gr_6(graph_6);

	Interface myInterface;
	int choice;

	draw_graph();
	
	cout << "\n\n";
	cout << "Select an action:\n";
	cout << "1. Graph interface \n";
	cout << "2. Running general tests \n";
	cout << "3. Running DFS test \n";
	cout << "\n";
	cout << "-->";
	cin >> choice;
	cout << "\n";
	cout << "\n";
	if (choice == 1) myInterface.calculate(Gr_1, Gr_2, Gr_3, Gr_4, Gr_5, Gr_6);
	if (choice == 2) checking_basic_graph_functions();
	if (choice == 3) Gr_2.dfs(8);

	return 0;
}

//================================
void checking_basic_graph_functions()
{
	string in = "in.txt";
	string out = "out.txt";
	Graph G(in);
	Graph H;
	Graph W(G);
	H = G;

	cout << "\t Graph G \n";
	G.print();
	cout << "\n\n\n";
	cout << "\t Graph H \n";
	H.print();
	cout << "\n\n\n";
	cout << "\t Graph W \n";
	W.print();
	cout << "\n\n\n";

	cout << "\t Graph W \n";
	W.vertex_adding(3);
	W.vertex_adding(4);
	W.edge_adding(1, 4);
	W.edge_adding(4, 1, 1);
	W.edge_adding(1, 5);
	W.edge_adding(5, 1);
	W.print();
	W.writing_graph_to_file(out);
	cout << "\n\n\n";
	
	cout << "\t Graph G \n";
	G.edge_deleting(1, 2);
	G.edge_deleting(1, 3);
	G.print();
	cout << "\n\n\n";
	cout << "\t Graph W \n";
	W.vertex_deleting(2);
	W.vertex_deleting(3);
	W.vertex_deleting(4);
	W.print();
	cout << "\n\n\n";

	cout << "\t Graph Q \n";
	Graph Q(out);
	Q.print();
}
//================================
void  draw_graph()
{
	cout << "   " << " "  << "(5)" << "-"  << "---" << "-"  << "(6)" << " "  << " "  << " "  << "   "  << "\n";
	cout << "   " << "/"  << " | " << "\\" << "   " << " "  << "   " << "\\" << " "  << " "  << "   "  << "\n";
	cout << "(0)" << " "  << " | " << " "  << "(3)" << " "  << "   " << " "  << "\\" << " "  << "   "  << "\n";
	cout << " | " << "\\" << " | " << "/"  << " | " << " "  << "   " << " "  << " "  << "\\" << "   "  << "\n";
	cout << " | " << " "  << "(2)" << " "  << " | " << " "  << "   " << " "  << " "  << " "  << "(7)"  << "\n";
	cout << " | " << "/"  << "   " << "\\" << " | " << " "  << "   " << " "  << " "  << " "  << "   "  << "\n";
	cout << "(1)" << " "  << "   " << " "  << "(4)" << " "  << "   " << " "  << " "  << " "  << "   "  << "\n";
	cout << "   " << "\\" << "   " << "/"  << "   " << "\\" << "   " << " "  << " "  << " "  << "   "  << "\n";
	cout << "   " << " "  << "(8)" << "-"  << "---" << "-"  << "(9)" << " "  << " "  << " "  << "   "  << "\n";
	cout << "   " << " "  << "   " << " "  << "   " << " "  << "   " << " "  << " "  << " "  << "   "  << "\n";
	cout << "   " << " "  << "   " << " "  << "   " << " "  << "   " << " "  << " "  << " "  << "(10)" << "\n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "   " << " "  << "(5)"  << "-" << "---"  << "-" << "(6)"  << " " << " " << " " << "   " << "\n";
	cout << "   " << "/"  << "   "  << " " << "   "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << "(0)" << " "  << "   "  << " " << "(3)"  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << " | " << " "  << "   "  << " " << " | "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << " | " << " "  << "   "  << " " << " | "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << " | " << " "  << "   "  << " " << " | "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << "(1)" << " "  << "   "  << " " << "(4)"  << " " << "(14)"  << " " << " " << " " << "   " << "\n";
	cout << "   " << "\\" << "   "  << "/" << "   "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << "(8)"  << " " << "   "  << " " << " | "  << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << " | "  << " " << "   "  << " " << "(13)" << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << " | "  << " " << "   "  << "/" << "   "  << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << "(11)" << "-" << "(12)" << " " << "   "  << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << " | "  << " " << " | "  << " " << "   "  << " " << " " << " " << "   " << "\n";
	cout << "   " << " "  << "(15)" << "-" << "(16)" << " " << "   "  << " " << " " << " " << "   " << "\n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "(0)<---(1)<---(3)-->(4)-->(5) \n";
	cout << " |      A      A           |  \n";
	cout << " |     /       |           V  \n";
	cout << " |    /        |          (6) \n";
	cout << " |   /         |           |  \n";
	cout << " |  /          |           |  \n";
	cout << " V /           |           V  \n";
	cout << "(2)           (9)<--(8)<--(7) \n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "       (3)---->(4)-->(5)       \n";
	cout << "        |       |              \n";
	cout << "        V       |              \n";
	cout << "(0)<---(1)      V              \n";
	cout << " |      |      (9)-------->(6) \n";
	cout << " |      |       |           |  \n";
	cout << " V      V       V           V  \n";
	cout << "(2)    (10)    (8)-------->(7) \n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "       7      2     2     3       \n";
	cout << "  (0)<---(1)<---(3)-->(4)-->(5)   \n";
	cout << "   |      A      A           |  7 \n";
	cout << "   |     /       |           V    \n";
	cout << " 9 |    /        |          (6)   \n";
	cout << "   |   /  8      | 11        |    \n";
	cout << "   |  /          |           |  6 \n";
	cout << "   V /           |           V    \n";
	cout << "  (2)           (9)<--(8)<--(7)   \n";
	cout << "                    9     5       \n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "       7      2     2     3       \n";
	cout << "  (0)----(1)----(3)---(4)---(5)   \n";
	cout << "   |      /      |           |  7 \n";
	cout << "   |     /       |           |    \n";
	cout << " 9 |    /        |          (6)   \n";
	cout << "   |   /  8      | 11        |    \n";
	cout << "   |  /          |           |  6 \n";
	cout << "   | /           |           |    \n";
	cout << "  (2)           (9)---(8)---(7)   \n";
	cout << "                    9     5       \n";
	cout << "\n";
	cout << "\n";
	cout << "\n";
	cout << "         5          \n";
	cout << "  (0)---------(1)   \n";
	cout << "   |          /|    \n";
	cout << "   |         / |    \n";
	cout << "   |        /  |    \n";
	cout << "   |       /   |    \n";
	cout << " 1 |    3 /    | 2  \n";
	cout << "   |     /     |    \n";
	cout << "   |    /      |    \n";
	cout << "   |   /       |    \n";
	cout << "   |  /        |    \n";
	cout << "   | /         |    \n";
	cout << "  (3)---------(2)   \n";
	cout << "         5        \n";
}
//================================