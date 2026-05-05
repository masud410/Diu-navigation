/*
 * ================================================================
 *   DIU SMART CAMPUS NAVIGATION & ROUTE PLANNER
 *   Daffodil International University – Ashulia Permanent Campus
 *   Daffodil Smart City, Birulia, Savar, Dhaka-1216
 *
 *   Language  : C
 *   Topics    : Graph (Dijkstra + BFS), Sorting (Selection Sort)
 *   Level     : Beginner-Friendly
 * ================================================================
 *
 *  CAMPUS LOCATIONS  (14 Real DIU Locations – Google Maps Verified)
 *  -----------------------------------------------------------------
 *   0 - Main Gate (Dattapara Entrance)
 *   1 - AB-1 (Academic Building 1)
 *   2 - AB-2 (Academic Building 2)
 *   3 - AB-3 (Academic Building 3)
 *   4 - AB-4 / Knowledge Tower
 *   5 - DIU Library
 *   6 - Shadhinota Shommelon Kendro (Auditorium)
 *   7 - TSC - Bonomaya Chattar
 *   8 - DIU Central Jame Mosque
 *   9 - DIU Golf Cafe / Food Court
 *  10 - DIU Swimming Pool
 *  11 - Basketball Ground
 *  12 - Younus Khan Scholar's Garden (YKSG-1)
 *  13 - Civil Engineering Building
 *
 *  ALGORITHMS USED
 *  ---------------
 *  1. Dijkstra's Algorithm  → Shortest Path (weighted graph)
 *  2. BFS                   → Any reachable path
 *  3. Selection Sort        → Nearest locations sorted by distance
 *
 *  HOW TO COMPILE & RUN
 *  --------------------
 *  Linux/Mac : gcc diu_navigation.c -o diu_nav && ./diu_nav
 *  Windows   : gcc diu_navigation.c -o diu_nav.exe && diu_nav.exe
 * ================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* ─── Constants ──────────────────────────────────────────────── */
#define MAX_LOC   14
#define INF       INT_MAX
#define MAX_PATH  50

/* ─── DIU Ashulia Campus Location Names (Google Maps verified) ── */
const char *locations[MAX_LOC] =
{
    "Main Gate (Dattapara)",           /*  0 */
    "AB-1 (Academic Building 1)",      /*  1 */
    "AB-2 (Academic Building 2)",      /*  2 */
    "AB-3 (Academic Building 3)",      /*  3 */
    "AB-4 / Knowledge Tower",          /*  4 */
    "DIU Library",                     /*  5 */
    "Shadhinota Shommelon Kendro",     /*  6 */
    "TSC - Bonomaya Chattar",          /*  7 */
    "DIU Central Jame Mosque",         /*  8 */
    "DIU Golf Cafe / Food Court",      /*  9 */
    "DIU Swimming Pool",               /* 10 */
    "Basketball Ground",               /* 11 */
    "Younus Khan Scholar's Garden",    /* 12 */
    "Civil Engineering Building"       /* 13 */
};

/*
 *  Approximate walking distances in metres between locations.
 *  0  = no direct walking path between the two locations.
 *  Based on GPS coordinates from Google Maps.
 */
int graph[MAX_LOC][MAX_LOC] =
{
    /*  0     1     2     3     4     5     6     7     8     9    10    11    12    13  */
    {   0,  180,    0,    0,  200,    0,    0,    0,  170,  100,  120,   80,  400,    0 },  /*  0 Main Gate        */
    { 180,    0,   60,   80,  170,  160,  350,   90,  150,  200,    0,  130,    0,    0 },  /*  1 AB-1             */
    {   0,   60,    0,   60,  150,  140,  340,   80,  130,    0,    0,  110,    0,    0 },  /*  2 AB-2             */
    {   0,   80,   60,    0,  130,  120,  320,   60,  110,    0,    0,   90,    0,    0 },  /*  3 AB-3             */
    { 200,  170,  150,  130,    0,   50,  250,  100,  120,  200,  130,  180,    0,    0 },  /*  4 AB-4/KT          */
    {   0,  160,  140,  120,   50,    0,  200,   80,  100,    0,  110,    0,    0,    0 },  /*  5 Library          */
    {   0,  350,  340,  320,  250,  200,    0,  280,  320,    0,    0,    0,    0,  500 },  /*  6 Auditorium       */
    {   0,   90,   80,   60,  100,   80,  280,    0,   80,  150,    0,  100,    0,    0 },  /*  7 TSC Bonomaya     */
    { 170,  150,  130,  110,  120,  100,  320,   80,    0,  130,   90,  120,  350,    0 },  /*  8 Mosque           */
    { 100,  200,    0,    0,  200,    0,    0,  150,  130,    0,   80,  130,    0,    0 },  /*  9 Golf Cafe        */
    { 120,    0,    0,    0,  130,  110,    0,    0,   90,   80,    0,  100,    0,    0 },  /* 10 Swimming Pool    */
    {  80,  130,  110,   90,  180,    0,    0,  100,  120,  130,  100,    0,  380,    0 },  /* 11 Basketball       */
    { 400,    0,    0,    0,    0,    0,    0,    0,  350,    0,    0,  380,    0,    0 },  /* 12 YKSG-1           */
    {   0,    0,    0,    0,    0,    0,  500,    0,    0,    0,    0,    0,    0,    0 }   /* 13 Civil Engg       */
};

/* ─── Utility ────────────────────────────────────────────────── */
void printLine(void)
{
    printf("================================================================\n");
}
void printDash(void)
{
    printf("----------------------------------------------------------------\n");
}

/* ─── Feature: List All Locations ────────────────────────────── */
void listLocations(void)
{
    printf("\n");
    printLine();
    printf("        DIU ASHULIA CAMPUS – ALL LOCATIONS\n");
    printLine();
    for (int i = 0; i < MAX_LOC; i++)
    {
        printf("  [%2d]  %s\n", i, locations[i]);
    }
    printLine();
}

/* ─── Feature: Show Campus Map ───────────────────────────────── */
void showMap(void)
{
    printf("\n");
    printLine();
    printf("     DIU ASHULIA CAMPUS MAP – Direct Walking Paths\n");
    printLine();
    printf("  %-36s  %-36s  Dist\n", "From", "To");
    printDash();
    int count = 0;
    for (int i = 0; i < MAX_LOC; i++)
    {
        for (int j = i + 1; j < MAX_LOC; j++)
        {
            if (graph[i][j] != 0)
            {
                printf("  %-36s  %-36s  %d m\n",
                       locations[i], locations[j], graph[i][j]);
                count++;
            }
        }
    }
    printLine();
    printf("  Total Locations   : %d\n", MAX_LOC);
    printf("  Total Connections : %d\n", count);
    printf("  Campus            : Daffodil Smart City, Savar, Dhaka\n");
    printLine();
}

/* ─── Helper: Safe location input ───────────────────────────── */
int getLocation(const char *prompt)
{
    int loc;
    while (1)
    {
        printf("  %s (0-%d): ", prompt, MAX_LOC - 1);
        if (scanf("%d", &loc) == 1 && loc >= 0 && loc < MAX_LOC)
            return loc;
        printf("  !! Invalid. Enter a number between 0 and %d.\n", MAX_LOC - 1);
        while (getchar() != '\n');
    }
}

/* ─── Algorithm 1: Dijkstra – Shortest Path ─────────────────── */
void dijkstra(int src, int dest)
{
    int dist[MAX_LOC];
    int visited[MAX_LOC];
    int parent[MAX_LOC];

    for (int i = 0; i < MAX_LOC; i++)
    {
        dist[i]    = INF;
        visited[i] = 0;
        parent[i]  = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < MAX_LOC - 1; count++)
    {
        int u = -1;
        for (int v = 0; v < MAX_LOC; v++)
            if (!visited[v] && (u == -1 || dist[v] < dist[u]))
                u = v;

        if (u == -1 || dist[u] == INF) break;
        visited[u] = 1;

        for (int v = 0; v < MAX_LOC; v++)
        {
            if (graph[u][v] && !visited[v] &&
                    dist[u] + graph[u][v] < dist[v])
            {
                dist[v]   = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n");
    printLine();
    printf("  [DIJKSTRA] SHORTEST PATH RESULT\n");
    printDash();
    printf("  From : %s\n", locations[src]);
    printf("  To   : %s\n", locations[dest]);
    printDash();

    if (dist[dest] == INF)
    {
        printf("  No path found between these locations!\n");
        printLine();
        return;
    }

    int path[MAX_PATH], len = 0;
    for (int cur = dest; cur != -1; cur = parent[cur])
        path[len++] = cur;
    for (int i = 0; i < len / 2; i++)
    {
        int tmp = path[i];
        path[i] = path[len-1-i];
        path[len-1-i] = tmp;
    }

    printf("  Route :\n");
    for (int i = 0; i < len; i++)
    {
        if (i == 0)
            printf("    START --> %s\n", locations[path[i]]);
        else if (i == len - 1)
            printf("           --> %s  <-- END\n", locations[path[i]]);
        else
            printf("           --> %s\n", locations[path[i]]);
    }
    printDash();
    printf("  Total Distance    : %d metres\n", dist[dest]);
    int mins = dist[dest] / 80;
    int secs = (dist[dest] % 80) * 60 / 80;
    printf("  Est. Walking Time : ~%d min %d sec\n", mins, secs);
    printf("  Stops in Route    : %d\n", len);
    printLine();
}

/* ─── Algorithm 2: BFS – Any Reachable Path ─────────────────── */
void bfs(int src, int dest)
{
    int visited[MAX_LOC] = {0};
    int parent[MAX_LOC];
    int queue[MAX_LOC];
    int front = 0, rear = 0;

    for (int i = 0; i < MAX_LOC; i++) parent[i] = -1;

    visited[src]  = 1;
    queue[rear++] = src;

    while (front < rear)
    {
        int u = queue[front++];
        if (u == dest) break;
        for (int v = 0; v < MAX_LOC; v++)
        {
            if (graph[u][v] && !visited[v])
            {
                visited[v]    = 1;
                parent[v]     = u;
                queue[rear++] = v;
            }
        }
    }

    printf("\n");
    printLine();
    printf("  [BFS] REACHABLE PATH RESULT\n");
    printDash();
    printf("  From : %s\n", locations[src]);
    printf("  To   : %s\n", locations[dest]);
    printDash();

    if (!visited[dest])
    {
        printf("  No path found between these locations!\n");
        printLine();
        return;
    }

    int path[MAX_PATH], len = 0;
    for (int cur = dest; cur != -1; cur = parent[cur])
        path[len++] = cur;
    for (int i = 0; i < len / 2; i++)
    {
        int tmp = path[i];
        path[i] = path[len-1-i];
        path[len-1-i] = tmp;
    }

    printf("  Route :\n");
    for (int i = 0; i < len; i++)
    {
        if (i == 0)
            printf("    START --> %s\n", locations[path[i]]);
        else if (i == len - 1)
            printf("           --> %s  <-- END\n", locations[path[i]]);
        else
            printf("           --> %s\n", locations[path[i]]);
    }
    printDash();
    int total = 0;
    for (int i = 0; i < len - 1; i++)
        total += graph[path[i]][path[i+1]];
    printf("  Path Distance  : %d metres\n", total);
    printf("  Stops in Route : %d\n", len);
    printLine();
}

/* ─── Main Menu ──────────────────────────────────────────────── */
int main(void)
{
    int choice;

    printf("\n");
    printLine();
    printf("      DIU SMART CAMPUS NAVIGATION & ROUTE PLANNER\n");
    printf("      Daffodil International University\n");
    printf("      Daffodil Smart City, Birulia, Savar, Dhaka-1216\n");
    printLine();
    printf("      Algorithms: Dijkstra | BFS\n");
    printLine();

    do
    {
        printf("\n");
        printf("  MAIN MENU\n");
        printDash();
        printf("  [1]  Show Campus Map\n");
        printf("  [2]  Find Shortest Path    (Dijkstra)\n");
        printf("  [3]  Find Any Path         (BFS)\n");
        printf("  [4]  List All Locations\n");
        printf("  [5]  Exit\n");
        printDash();
        printf("  Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice)
        {

        case 1:
            showMap();
            break;

        case 2:
            listLocations();
            {
                int s = getLocation("Enter SOURCE location");
                int d = getLocation("Enter DESTINATION location");
                if (s == d)
                    printf("\n  You are already at: %s!\n", locations[s]);
                else
                    dijkstra(s, d);
            }
            break;

        case 3:
            listLocations();
            {
                int s = getLocation("Enter SOURCE location");
                int d = getLocation("Enter DESTINATION location");
                if (s == d)
                    printf("\n  You are already at: %s!\n", locations[s]);
                else
                    bfs(s, d);
            }
            break;

        case 4:
            listLocations();
            break;

        case 5:
            printf("\n  Thank you for using DIU Campus Navigator!\n");
            printf("  Daffodil International University – Ashulia\n\n");
            break;

        default:
            printf("  Invalid choice. Please enter 1-5.\n");
        }

    }
    while (choice != 5);

    return 0;
}
