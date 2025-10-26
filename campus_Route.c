#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_LOCATIONS 20
#define INF INT_MAX

// Structure to represent locations in SRM TRP campus
typedef struct {
    int id;
    char name[100];
} Location;

// Graph structure using adjacency matrix
typedef struct {
    int vertices;
    int adjMatrix[MAX_LOCATIONS][MAX_LOCATIONS];
    Location locations[MAX_LOCATIONS];
} Graph;

// Function to initialize the graph
void initGraph(Graph *g, int vertices) {
    g->vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

// Function to add edge (bidirectional road)
void addEdge(Graph *g, int src, int dest, int distance) {
    g->adjMatrix[src][dest] = distance;
    g->adjMatrix[dest][src] = distance;
}

// Function to add location
void addLocation(Graph *g, int id, const char *name) {
    g->locations[id].id = id;
    strcpy(g->locations[id].name, name);
}

// Dijkstra's Algorithm for shortest path
void dijkstra(Graph *g, int start, int distances[], int parent[]) {
    int visited[MAX_LOCATIONS] = {0};
    
    for (int i = 0; i < g->vertices; i++) {
        distances[i] = INF;
        parent[i] = -1;
    }
    distances[start] = 0;
    
    for (int count = 0; count < g->vertices - 1; count++) {
        int minDist = INF, minIndex = -1;
        
        // Find minimum distance vertex
        for (int v = 0; v < g->vertices; v++) {
            if (!visited[v] && distances[v] < minDist) {
                minDist = distances[v];
                minIndex = v;
            }
        }
        
        if (minIndex == -1) break;
        visited[minIndex] = 1;
        
        // Update distances
        for (int v = 0; v < g->vertices; v++) {
            if (!visited[v] && g->adjMatrix[minIndex][v] != INF &&
                distances[minIndex] != INF &&
                distances[minIndex] + g->adjMatrix[minIndex][v] < distances[v]) {
                distances[v] = distances[minIndex] + g->adjMatrix[minIndex][v];
                parent[v] = minIndex;
            }
        }
    }
}

// Function to print path from source to destination
void printPath(Graph *g, int parent[], int dest) {
    if (parent[dest] == -1) {
        printf("%s", g->locations[dest].name);
        return;
    }
    printPath(g, parent, parent[dest]);
    printf(" -> %s", g->locations[dest].name);
}

// Function to display route details
void displayRoute(Graph *g, int start, int end) {
    int distances[MAX_LOCATIONS], parent[MAX_LOCATIONS];
    
    dijkstra(g, start, distances, parent);
    
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║          OPTIMAL BUS ROUTE CALCULATION                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n\n");
    
    printf("From: %s\n", g->locations[start].name);
    printf("To:   %s\n\n", g->locations[end].name);
    
    if (distances[end] == INF) {
        printf("❌ No route available between these locations.\n");
        return;
    }
    
    printf("📍 Optimal Route:\n   ");
    printPath(g, parent, end);
    printf("\n\n");
    printf("📏 Total Distance: %d meters\n", distances[end]);
    printf("⏱️  Estimated Time: %.1f minutes (at 20 km/h avg)\n", 
           (distances[end] / 1000.0) * 3.0);
    printf("🌱 CO2 Saved: %.2f kg (vs individual vehicles)\n", 
           distances[end] * 0.00015);
}

// Function to find optimal bus stops covering all locations
void optimizeBusStops(Graph *g) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║          BUS STOP OPTIMIZATION ANALYSIS                  ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n\n");
    
    int centralityScore[MAX_LOCATIONS] = {0};
    
    // Calculate centrality (sum of distances to all other nodes)
    for (int i = 0; i < g->vertices; i++) {
        int distances[MAX_LOCATIONS], parent[MAX_LOCATIONS];
        dijkstra(g, i, distances, parent);
        
        for (int j = 0; j < g->vertices; j++) {
            if (distances[j] != INF) {
                centralityScore[i] += distances[j];
            }
        }
    }
    
    printf("🚏 Recommended Bus Stops (by centrality):\n\n");
    
    // Sort and display top 5 locations
    for (int k = 0; k < 5 && k < g->vertices; k++) {
        int minScore = INT_MAX, minIdx = -1;
        for (int i = 0; i < g->vertices; i++) {
            if (centralityScore[i] < minScore && centralityScore[i] > 0) {
                minScore = centralityScore[i];
                minIdx = i;
            }
        }
        if (minIdx != -1) {
            printf("   %d. %s (Centrality Score: %d)\n", 
                   k + 1, g->locations[minIdx].name, centralityScore[minIdx]);
            centralityScore[minIdx] = 0;
        }
    }
}

// Display menu
void displayMenu(Graph *g) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║      SRM TRP CAMPUS BUS ROUTE OPTIMIZATION SYSTEM        ║\n");
    printf("║         SDG 11: Sustainable Cities & Communities         ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n\n");
    
    printf("Campus Locations:\n");
    for (int i = 0; i < g->vertices; i++) {
        printf("  %d. %s\n", i, g->locations[i].name);
    }
}

int main() {
    Graph campus;
    
    // Initialize campus graph with 10 locations from SRM TRP
    initGraph(&campus, 10);
    
    // Add locations based on the map
    addLocation(&campus, 0, "Main Gate");
    addLocation(&campus, 1, "SRM TRP Engineering College");
    addLocation(&campus, 2, "SRM Trichy College of Nursing");
    addLocation(&campus, 3, "Staff Quarters Block");
    addLocation(&campus, 4, "SRM Institute of Science & Technology");
    addLocation(&campus, 5, "Central Library");
    addLocation(&campus, 6, "Sports Complex");
    addLocation(&campus, 7, "Student Hostel Block A");
    addLocation(&campus, 8, "Student Hostel Block B");
    addLocation(&campus, 9, "Medical Center");
    
    // Add edges with approximate distances in meters (based on typical campus layout)
    addEdge(&campus, 0, 1, 300);  // Main Gate to Engineering College
    addEdge(&campus, 0, 2, 450);  // Main Gate to Nursing College
    addEdge(&campus, 1, 4, 250);  // Engineering to Science Institute
    addEdge(&campus, 1, 5, 200);  // Engineering to Library
    addEdge(&campus, 2, 3, 180);  // Nursing to Staff Quarters
    addEdge(&campus, 2, 9, 150);  // Nursing to Medical Center
    addEdge(&campus, 3, 4, 220);  // Staff Quarters to Science Institute
    addEdge(&campus, 4, 5, 280);  // Science Institute to Library
    addEdge(&campus, 5, 6, 320);  // Library to Sports Complex
    addEdge(&campus, 5, 7, 400);  // Library to Hostel A
    addEdge(&campus, 6, 7, 200);  // Sports Complex to Hostel A
    addEdge(&campus, 7, 8, 150);  // Hostel A to Hostel B
    addEdge(&campus, 8, 9, 250);  // Hostel B to Medical Center
    addEdge(&campus, 4, 9, 350);  // Science Institute to Medical Center
    
    int choice, start, end;
    
    while (1) {
        displayMenu(&campus);
        
        printf("\n🚌 Menu Options:\n");
        printf("   1. Find Shortest Route\n");
        printf("   2. Optimize Bus Stop Locations\n");
        printf("   3. View All Routes from a Location\n");
        printf("   4. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("\nEnter starting location (0-%d): ", campus.vertices - 1);
                scanf("%d", &start);
                printf("Enter destination location (0-%d): ", campus.vertices - 1);
                scanf("%d", &end);
                
                if (start >= 0 && start < campus.vertices && 
                    end >= 0 && end < campus.vertices) {
                    displayRoute(&campus, start, end);
                } else {
                    printf("\n❌ Invalid location numbers!\n");
                }
                break;
                
            case 2:
                optimizeBusStops(&campus);
                break;
                
            case 3:
                printf("\nEnter starting location (0-%d): ", campus.vertices - 1);
                scanf("%d", &start);
                
                if (start >= 0 && start < campus.vertices) {
                    int distances[MAX_LOCATIONS], parent[MAX_LOCATIONS];
                    dijkstra(&campus, start, distances, parent);
                    
                    printf("\n📊 All Routes from %s:\n\n", campus.locations[start].name);
                    for (int i = 0; i < campus.vertices; i++) {
                        if (i != start && distances[i] != INF) {
                            printf("To %s: %d meters\n", 
                                   campus.locations[i].name, distances[i]);
                        }
                    }
                } else {
                    printf("\n❌ Invalid location number!\n");
                }
                break;
                
            case 4:
                printf("\n✅ Thank you for using Campus Bus Route Optimizer!\n");
                printf("🌱 Together towards sustainable campus transport!\n\n");
                exit(0);
                
            default:
                printf("\n❌ Invalid choice! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
    
    return 0;
}