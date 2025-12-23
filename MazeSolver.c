using System;
using System.Collections.Generic;

class Node
{
    public int X, Y, Z;
    public int G, H;
    public Node Parent;

    public int F => G + H;

    public Node(int x, int y, int z)
    {
        X = x; Y = y; Z = z;
    }
}

class Program
{
    static int sizeX = 5, sizeY = 5, sizeZ = 5;
    static bool[,,] obstacles = new bool[sizeX, sizeY, sizeZ];

    static void Main()
    {
        // Example obstacle
        obstacles[2, 2, 2] = true;

        Node start = new Node(0, 0, 0);
        Node end = new Node(4, 4, 4);

        List<Node> path = FindPath(start, end);

        if (path == null)
        {
            Console.WriteLine("No path found");
            return;
        }

        Console.WriteLine("Path:");
        foreach (var n in path)
        {
            Console.WriteLine($"({n.X}, {n.Y}, {n.Z})");
        }
    }

    static List<Node> FindPath(Node start, Node end)
    {
        List<Node> open = new List<Node>();
        List<Node> closed = new List<Node>();

        open.Add(start);

        while (open.Count > 0)
        {
            open.Sort((a, b) => a.F.CompareTo(b.F));
            Node current = open[0];
            open.Remove(current);
            closed.Add(current);

            if (current.X == end.X &&
                current.Y == end.Y &&
                current.Z == end.Z)
            {
                return GetPath(current);
            }

            foreach (var neighbor in GetNeighbors(current))
            {
                if (closed.Exists(n => SamePos(n, neighbor)))
                    continue;

                neighbor.G = current.G + 1;
                neighbor.H = Heuristic(neighbor, end);
                neighbor.Parent = current;

                if (!open.Exists(n => SamePos(n, neighbor)))
                    open.Add(neighbor);
            }
        }
        return null;
    }

    static List<Node> GetNeighbors(Node node)
    {
        List<Node> neighbors = new List<Node>();
        int[] d = { -1, 0, 1 };

        foreach (int dx in d)
        foreach (int dy in d)
        foreach (int dz in d)
        {
            if (dx == 0 && dy == 0 && dz == 0)
                continue;

            int nx = node.X + dx;
            int ny = node.Y + dy;
            int nz = node.Z + dz;

            if (nx >= 0 && ny >= 0 && nz >= 0 &&
                nx < sizeX && ny < sizeY && nz < sizeZ &&
                !obstacles[nx, ny, nz])
            {
                neighbors.Add(new Node(nx, ny, nz));
            }
        }
        return neighbors;
    }

    static int Heuristic(Node a, Node b)
    {
        return Math.Abs(a.X - b.X) +
               Math.Abs(a.Y - b.Y) +
               Math.Abs(a.Z - b.Z);
    }

    static bool SamePos(Node a, Node b)
    {
        return a.X == b.X && a.Y == b.Y && a.Z == b.Z;
    }

    static List<Node> GetPath(Node node)
    {
        List<Node> path = new List<Node>();
        while (node != null)
        {
            path.Add(node);
            node = node.Parent;
        }
        path.Reverse();
        return path;
    }
}
