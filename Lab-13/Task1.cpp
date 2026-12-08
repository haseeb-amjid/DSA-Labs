#include <iostream>
using namespace std;
const int MAXV = 100;
const int MAXE = 500;
struct AdjNode
{
    int vertex;
    int weight;
    AdjNode* next;
};
AdjNode* head[MAXV];
int V;
int E;
int edgeU[MAXE];
int edgeV[MAXE];
int edgeW[MAXE];
int parentSet[MAXV];
int primEdgeU[MAXV];
int primEdgeV[MAXV];
int kruskalEdgeU[MAXV];
int kruskalEdgeV[MAXV];
void addEdge(int u, int v, int w)
{
    AdjNode* node1 = new AdjNode;
    node1->vertex = v;
    node1->weight = w;
    node1->next = head[u];
    head[u] = node1;
    AdjNode* node2 = new AdjNode;
    node2->vertex = u;
    node2->weight = w;
    node2->next = head[v];
    head[v] = node2;
}
int primMST()
{
    bool inMST[MAXV];
    int key[MAXV];
    int parent[MAXV];
    for(int i = 0; i < V; i++)
    {
        inMST[i] = false;
        key[i] = 1000000;
        parent[i] = -1;
    }
    key[0] = 0;
    for(int count = 0; count < V; count++)
    {
        int u = -1;
        int minKey = 1000000;
        for(int v = 0; v < V; v++)
        {
            if(inMST[v] == false && key[v] < minKey)
            {
                minKey = key[v];
                u = v;
            }
        }
        inMST[u] = true;
        for(AdjNode* node = head[u]; node != NULL; node = node->next)
        {
            int v = node->vertex;
            int w = node->weight;
            if(inMST[v] == false && w < key[v])
            {
                key[v] = w;
                parent[v] = u;
            }
        }
    }
    int totalCost = 0;
    cout << "Edges selected by Prim's Algorithm:" << endl;
    for(int i = 1; i < V; i++)
    {
        cout << parent[i] << " - " << i << " weight " << key[i] << endl;
        primEdgeU[i - 1] = parent[i];
        primEdgeV[i - 1] = i;
        totalCost = totalCost + key[i];
    }
    cout << "Total cost of MST using Prim's Algorithm: " << totalCost << endl;
    return totalCost;
}
int findSet(int i)
{
    if(parentSet[i] == i)
    {
        return i;
    }
    parentSet[i] = findSet(parentSet[i]);
    return parentSet[i];
}
void unionSet(int a, int b)
{
    int ra = findSet(a);
    int rb = findSet(b);
    parentSet[ra] = rb;
}
int kruskalMST()
{
    for(int i = 0; i < E - 1; i++)
    {
        int minIndex = i;
        for(int j = i + 1; j < E; j++)
        {
            if(edgeW[j] < edgeW[minIndex])
            {
                minIndex = j;
            }
        }
        int tempU = edgeU[i];
        int tempV = edgeV[i];
        int tempW = edgeW[i];
        edgeU[i] = edgeU[minIndex];
        edgeV[i] = edgeV[minIndex];
        edgeW[i] = edgeW[minIndex];
        edgeU[minIndex] = tempU;
        edgeV[minIndex] = tempV;
        edgeW[minIndex] = tempW;
    }
    for(int i = 0; i < V; i++)
    {
        parentSet[i] = i;
    }
    int totalCost = 0;
    int edgeCount = 0;
    cout << "Edges selected by Kruskal's Algorithm:" << endl;
    for(int i = 0; i < E; i++)
    {
        int u = edgeU[i];
        int v = edgeV[i];
        int w = edgeW[i];
        if(findSet(u) != findSet(v))
        {
            unionSet(u, v);
            cout << u << " - " << v << " weight " << w << endl;
            kruskalEdgeU[edgeCount] = u;
            kruskalEdgeV[edgeCount] = v;
            totalCost = totalCost + w;
            edgeCount++;
        }
        if(edgeCount == V - 1)
        {
            break;
        }
    }
    cout << "Total cost of MST using Kruskal's Algorithm: " << totalCost << endl;
    return totalCost;
}
bool edgeExists(int a, int b, int arrU[], int arrV[], int n)
{
    for(int i = 0; i < n; i++)
    {
        if((arrU[i] == a && arrV[i] == b) || (arrU[i] == b && arrV[i] == a))
        {
            return true;
        }
    }
    return false;
}
int main()
{
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    for(int i = 0; i < V; i++)
    {
        head[i] = NULL;
    }
    for(int i = 0; i < E; i++)
    {
        int u, v, w;
        cout << "Enter edge " << i + 1 << " (u v weight): ";
        cin >> u >> v >> w;
        addEdge(u, v, w);
        edgeU[i] = u;
        edgeV[i] = v;
        edgeW[i] = w;
    }
    int primCost = primMST();
    int kruskalCost = kruskalMST();
    cout << "Comparison of Prim's and Kruskal's MST:" << endl;
    if(primCost == kruskalCost)
    {
        cout << "MST cost from both algorithms is the SAME: " << primCost << endl;
    }
    else
    {
        cout << "MST cost from both algorithms is DIFFERENT" << endl;
    }
    bool identical = true;
    for(int i = 0; i < V - 1; i++)
    {
        if(edgeExists(primEdgeU[i], primEdgeV[i], kruskalEdgeU, kruskalEdgeV, V - 1) == false)
        {
            identical = false;
        }
    }
    if(identical == true)
    {
        cout << "The set of edges selected is IDENTICAL in both algorithms" << endl;
    }
    else
    {
        cout << "The set of edges selected is DIFFERENT, although the total cost matches" << endl;
    }
    return 0;
}