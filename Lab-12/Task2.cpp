#include <iostream>
#include <queue>
using namespace std;
class Graph{
    int V;
    int** adjList;
    int* adjCount;
public:
    Graph(int vertices){
        V=vertices;
        adjList=new int*[V];
        adjCount=new int[V];
        for(int i=0;i<V;i++){
            adjList[i]=new int[V];
            adjCount[i]=0;
        }
    }
    ~Graph(){
        for(int i=0;i<V;i++) delete[] adjList[i];
        delete[] adjList;
        delete[] adjCount;
    }
    void addEdge(int u,int v){
        adjList[u][adjCount[u]]=v;
        adjCount[u]++;
        adjList[v][adjCount[v]]=u;
        adjCount[v]++;
    }
    void displayAdjList(){
        cout<<"Adjacency List Representation of the Graph:"<<endl;
        for(int i=0;i<V;i++){
            cout<<i<<": ";
            for(int j=0;j<adjCount[i];j++) cout<<adjList[i][j]<<" ";
            cout<<endl;
        }
    }
    void BFS(int start){
        bool* visited=new bool[V];
        for(int i=0;i<V;i++) visited[i]=false;
        queue<int> q;
        visited[start]=true;
        q.push(start);
        cout<<"BFS Traversal starting from vertex "<<start<<": ";
        while(!q.empty()){
            int node=q.front();
            q.pop();
            cout<<node<<" ";
            for(int j=0;j<adjCount[node];j++){
                int neighbor=adjList[node][j];
                if(!visited[neighbor]){
                    visited[neighbor]=true;
                    q.push(neighbor);
                }
            }
        }
        cout<<endl;
        delete[] visited;
    }
    void DFSUtil(int node,bool* visited){
        visited[node]=true;
        cout<<node<<" ";
        for(int j=0;j<adjCount[node];j++){
            int neighbor=adjList[node][j];
            if(!visited[neighbor]) DFSUtil(neighbor,visited);
        }
    }
    void DFS(int start){
        bool* visited=new bool[V];
        for(int i=0;i<V;i++) visited[i]=false;
        cout<<"DFS Traversal starting from vertex "<<start<<": ";
        DFSUtil(start,visited);
        cout<<endl;
        delete[] visited;
    }
    bool isCyclicUtil(int node,bool* visited,int parent){
        visited[node]=true;
        for(int j=0;j<adjCount[node];j++){
            int neighbor=adjList[node][j];
            if(!visited[neighbor]){
                if(isCyclicUtil(neighbor,visited,node)) return true;
            }
            else if(neighbor!=parent) return true;
        }
        return false;
    }
    bool isCyclic(){
        bool* visited=new bool[V];
        for(int i=0;i<V;i++) visited[i]=false;
        bool result=false;
        for(int i=0;i<V;i++){
            if(!visited[i]){
                if(isCyclicUtil(i,visited,-1)){
                    result=true;
                    break;
                }
            }
        }
        delete[] visited;
        return result;
    }
};
int main(){
    int n,e;
    cout<<"Enter number of vertices: ";
    cin>>n;
    cout<<"Enter number of edges: ";
    cin>>e;
    Graph g(n);
    cout<<"Enter each edge as two vertices (u v):"<<endl;
    for(int i=0;i<e;i++){
        int u,v;
        cin>>u>>v;
        g.addEdge(u,v);
    }
    g.displayAdjList();
    int start;
    cout<<"Enter starting vertex for BFS and DFS: ";
    cin>>start;
    g.BFS(start);
    g.DFS(start);
    if(g.isCyclic()) cout<<"Cycle Detected in Graph"<<endl;
    else cout<<"No Cycle Found in Graph"<<endl;
    return 0;
}