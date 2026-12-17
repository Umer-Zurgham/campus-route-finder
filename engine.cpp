// Campus Route Finder
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 20;      // maximum places
const int INF = 1000000; // means "not reached yet"

string places[MAX];
struct Road
{
    int to;
    int metres;
    Road *next;
}; // linked list node
Road *graph[MAX] = {NULL}; // adjacency list: one linked list per place
int total = 0;             // number of places

// Hash table: place name -> position in places[] (linear probing)
const int SIZE = 41;
int table[SIZE]; // stores position + 1, 0 means empty

int findSlot(string name)
{
    int sum = 0;
    for (int i = 0; i < (int)name.length(); i++)
        sum = (sum * 31 + name[i]) % SIZE;
    while (table[sum] != 0 && places[table[sum] - 1] != name)
        sum = (sum + 1) % SIZE;
    return sum;
}

int findPlace(string name)

{
    return table[findSlot(name)] - 1;
}

int addPlace(string name)
{
    int i = findPlace(name);

    if (i == -1 && total < MAX)
    {
        i = total;
        places[total++] = name;
        table[findSlot(name)] = i + 1;
    }
    return i;
}

// Insert at the head of the linked list
void addRoad(int from, int to, int metres)
{
    graph[from] = new Road{to, metres, graph[from]};
}

void loadRoads()
{
    ifstream file("roads.txt");
    string a, b;
    int metres;
    while (file >> a >> b >> metres)
    {
        int i = addPlace(a), j = addPlace(b);
        if (i == -1 || j == -1)
            continue;
        addRoad(i, j, metres);
        addRoad(j, i, metres); // two-way road
    }
}

// Dijkstra: always visit the nearest unvisited place next
void shortestDistance(int start, int dist[], int parent[])
{
    bool visited[MAX] = {false};
    dist[start] = 0;
    for (int step = 0; step < total; step++)
    {
        int u = -1;
        for (int i = 0; i < total; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        visited[u] = true;
        for (Road *r = graph[u]; r != NULL; r = r->next)
        {
            int v = r->to;
            if (dist[u] + r->metres < dist[v])
            {
                dist[v] = dist[u] + r->metres;
                parent[v] = u;
            }
        }
    }
}

// BFS with a queue: visit places level by level
void fewestStops(int start, int dist[], int parent[])
{
    int queue[MAX], front = 0, rear = 0;
    dist[start] = 0;
    queue[rear++] = start;
    while (front < rear)
    {
        int u = queue[front++];
        for (Road *r = graph[u]; r != NULL; r = r->next)
        {
            int v = r->to;
            if (dist[v] == INF)
            {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                queue[rear++] = v;
            }
        }
    }
}

// Follow parents backwards; a stack puts the path in the right order
void printPath(int end, int length, int parent[])
{
    int stack[MAX], top = 0;
    for (int v = end; v != -1; v = parent[v])
        stack[top++] = v;
    cout << "{\"total\":" << length << ",\"path\":[";
    while (top > 0)
    {
        cout << "\"" << places[stack[--top]] << "\"";
        if (top > 0)
            cout << ",";
    }
    cout << "]}";
}

int main(int argc, char *argv[])
{
    loadRoads();
    string command = argc > 1 ? argv[1] : "";

    if (command == "places")
    {
        cout << "{\"places\":[";
        for (int i = 0; i < total; i++)
            cout << (i ? "," : "") << "\"" << places[i] << "\"";
        cout << "],\"roads\":[";
        bool first = true;
        for (int i = 0; i < total; i++)
            for (Road *r = graph[i]; r != NULL; r = r->next)
                if (i < r->to)
                { // print each road once
                    cout << (first ? "" : ",") << "[" << i << "," << r->to << "," << r->metres << "]";
                    first = false;
                }
        cout << "]}";
        return 0;
    }

    int start = argc == 4 ? findPlace(argv[2]) : -1;
    int end = argc == 4 ? findPlace(argv[3]) : -1;
    if (start == -1 || end == -1)
    {
        cout << "{\"error\":\"Unknown place\"}";
        return 0;
    }

    int dist[MAX], parent[MAX];
    for (int i = 0; i < total; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }

    if (command == "stops")
        fewestStops(start, dist, parent);
    else
        shortestDistance(start, dist, parent);

    if (dist[end] == INF)
        cout << "{\"error\":\"No route\"}";
    else
        printPath(end, dist[end], parent);
    return 0;
}
