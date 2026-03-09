#include <iostream>

#define INF 999
#define V 5 // Número de vértices (Bairros)

using namespace std;

// Array com os nomes dos vértices
string bairros[V] = {"Centro", "Jundiai", "Vila Jaiara", "Recanto do Sol", "Cidade Universitaria"};

// Encontra o vértice com a menor distância
int menorDistancia(int dist[], bool visitado[]) {
    int min = INF, min_index;
    for (int v = 0; v < V; v++)
        if (visitado[v] == false && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    return min_index;
}

// Dijkstra para encontrar o menor percurso
void dijkstra(int grafo[V][V], int origem, int destino) {
    int dist[V]; 
    bool visitado[V]; 

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visitado[i] = false;
    }

    dist[origem] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = menorDistancia(dist, visitado);
        visitado[u] = true;

        for (int v = 0; v < V; v++)
            if (!visitado[v] && grafo[u][v] && dist[u] != INF && dist[u] + grafo[u][v] < dist[v])
                dist[v] = dist[u] + grafo[u][v];
    }

    // Exibição do menor percurso
    cout << "\n----------------------------------------\n";
    cout << "ROTA ENCONTRADA!\n";
    if (dist[destino] == INF) {
        cout << "Nao ha caminho viavel entre " << bairros[origem] << " e " << bairros[destino] << ".\n";
    } else {
        cout << "O menor percurso de " << bairros[origem] << " ate " << bairros[destino] << " e de: " << dist[destino] << " km.\n";
    }
    cout << "----------------------------------------\n";
}


int main() {
    // Matriz de Adjacência: Representação do Grafo Ponderado
    int grafo[V][V] = {
        {  0,   3,   5, INF,   4}, // 0: Centro
        {  3,   0, INF, INF,   6}, // 1: Jundiai
        {  5, INF,   0,   4,   7}, // 2: Vila Jaiara
        {INF, INF,   4,   0, INF}, // 3: Recanto do Sol
        {  4,   6,   7, INF,   0}  // 4: Cidade Universitaria
    };

    int origem, destino;

    cout << "=======================================\n";
    cout << " SISTEMA DE ROTAS URBANAS (GRAFOS) \n";
    cout << "=======================================\n";
    cout << "Mapa de Bairros Disponiveis:\n";
    for(int i = 0; i < V; i++) {
        cout << "[" << i << "] " << bairros[i] << "\n";
    }
    
    cout << "\nDigite o numero do bairro de ORIGEM: ";
    cin >> origem;
    
    cout << "Digite o numero do bairro de DESTINO: ";
    cin >> destino;

    if(origem >= 0 && origem < V && destino >= 0 && destino < V) {
        dijkstra(grafo, origem, destino);
    } else {
        cout << "\nErro: Bairro invalido selecionado. Tente novamente.\n";
    }

    return 0;
}
