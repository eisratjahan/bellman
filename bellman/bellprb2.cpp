#include <bits/stdc++.h>
using namespace std;

class Edge
{
public:
    int u, v;
    long long c;
    Edge(int u, int v, long long c)
    {
        this->u = u;
        this->v = v;
        this->c = c;
    }
};

const int N = 200 + 5;
long long dis[N];
bool bad[N];
vector<int> adj[N];

int main()
{
    int n, setNo = 1;
    while (cin >> n)
    {
        vector<int> busy(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> busy[i];

        int r;
        cin >> r;

        vector<Edge> EdgeList;

        for (int i = 1; i <= n; i++)
        {
            adj[i].clear();
            bad[i] = false;
        }

        while (r--)
        {
            int u, v;
            cin >> u >> v;
            long long cost = (busy[v] - busy[u]);
            cost = cost * cost * cost;

            EdgeList.push_back(Edge(u, v, cost));
            adj[u].push_back(v);
        }


        for (int i = 1; i <= n; i++)
            dis[i] = LLONG_MAX;

        dis[1] = 0;


        for (int i = 1; i <= n - 1; i++)
        {
            for (Edge ed : EdgeList)
            {
                int u = ed.u;
                int v = ed.v;
                long long c = ed.c;

                if (dis[u] < LLONG_MAX && dis[u] + c < dis[v])
                {
                    dis[v] = dis[u] + c;
                }
            }
        }

        queue<int> q;

        for (Edge ed : EdgeList)
        {
            int u = ed.u;
            int v = ed.v;
            long long c = ed.c;

            if (dis[u] < LLONG_MAX && dis[u] + c < dis[v])
            {
                if (!bad[v])
                {
                    bad[v] = true;
                    q.push(v);
                }
            }
        }

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (int nxt : adj[node])
            {
                if (!bad[nxt])
                {
                    bad[nxt] = true;
                    q.push(nxt);
                }
            }
        }

        int qCount;
        cin >> qCount;

        cout << "Set #" << setNo++ << "\n";

        while (qCount--)
        {
            int x;
            cin >> x;

            if (dis[x] == LLONG_MAX || bad[x] || dis[x] < 3)
                cout << "?\n";
            else
                cout << dis[x] << "\n";
        }
    }
    return 0;
}
