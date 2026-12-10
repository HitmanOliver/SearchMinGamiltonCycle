#include <iostream>
#include <vector>
#include <climits>

using namespace std;

// Поиск гамильтоновых циклов в графе и поиск минимального цикла с помощью метода ветвей и границ.

struct SearchingContext {
    vector<vector<int>> AdjacencyMatrix;
    int MatrixSize = 0; 
    int lowerBound = 0;
    int upperBound = INT_MAX;
    int visitedCount = 0;
    vector<bool> visited;
    vector<int> bestGamiltonPath;
    vector<int> path;
    vector<int> VertexMinPath;
};

void InitAdjacencyMatrix(vector<vector<int>>& matrix, int size) {
    matrix.assign(size, vector<int>(size, -1));
}

void AddAdjVertexToMatrix(vector<vector<int>>& matrix, int vert, int adjVert, int weight) {
    matrix[vert - 1][adjVert - 1] = weight;
    matrix[adjVert - 1][vert - 1] = weight;
}

void DFSearch(SearchingContext& data, int v1) {
    if (data.visitedCount == data.MatrixSize) {
        if (data.AdjacencyMatrix[v1][0] != -1) {
            for (size_t v = 0; v < data.path.size(); v++) {
                cout << "v" << data.path[v] << " -> ";
            }
            cout << "v" << data.path[0] << endl;
        }
    } else {
        for (int i = 0; i < data.MatrixSize; i++) {
            if (data.visited[i] || data.AdjacencyMatrix[v1][i] == -1) continue;
            
            data.visited[i] = true;
            data.path.push_back(i + 1);
            data.visitedCount++;
            
            DFSearch(data, i);
        }
    }
    data.visited[v1] = false;
    data.visitedCount--; 
    data.path.pop_back();
}

void FindGamiltonCycles(SearchingContext& data) {
    data.visited.assign(data.MatrixSize, false);
    data.path.clear();
    data.visited[0] = true;
    data.visitedCount = 1;
    data.path.push_back(1);
    DFSearch(data, 0); 
}

// Расчёт начальной нижней границы 
void calcLB(SearchingContext& data) {
    data.VertexMinPath.clear();
    data.lowerBound = 0;

    for (int i = 0; i < data.MatrixSize; i++) {
        int minEdge = INT_MAX;
        for (int j = 0; j < data.MatrixSize; j++) {
            if (data.AdjacencyMatrix[i][j] != -1 && data.AdjacencyMatrix[i][j] < minEdge) {
                minEdge = data.AdjacencyMatrix[i][j];
            }
        }
        // Если у вершины вообще нет рёбер, цикл невозможен
        if (minEdge == INT_MAX) {
            data.lowerBound = INT_MAX;
            return;
        }
        data.VertexMinPath.push_back(minEdge);
        data.lowerBound += minEdge;
    }
}

void DoSearchMinGamiltonCycle(SearchingContext& data, int v1, int currentCost, int currentLB) {
    if (data.visitedCount == data.MatrixSize) {
        if (data.AdjacencyMatrix[v1][0] != -1) {
            int totalCost = currentCost + data.AdjacencyMatrix[v1][0];
            if (totalCost < data.upperBound) {
                data.upperBound = totalCost;
                data.bestGamiltonPath = data.path;
            }
        }
    } else {
        for (int i = 0; i < data.MatrixSize; i++) {
            if (data.visited[i] || data.AdjacencyMatrix[v1][i] == -1) continue;
            int nextLB = currentLB - data.VertexMinPath[v1] + data.AdjacencyMatrix[v1][i];
            if (nextLB >= data.upperBound) continue;

            data.visited[i] = true;
            data.path.push_back(i + 1);
            data.visitedCount++;

            DoSearchMinGamiltonCycle(data, i, currentCost + data.AdjacencyMatrix[v1][i], nextLB);
        }
    }
    data.visited[v1] = false;
    data.visitedCount--; 
    data.path.pop_back();
}

void SearchMinGamiltonCycle(SearchingContext& data) {
    calcLB(data);
    if (data.lowerBound == INT_MAX) {
        cout << "В графе есть изолированные вершины, гамильтонов цикл невозможен." << endl;
        return;
    }

    data.visited.assign(data.MatrixSize, false);
    data.path.clear();
    data.bestGamiltonPath.clear();
    data.upperBound = INT_MAX;

    data.visited[0] = true;
    data.visitedCount = 1;
    data.path.push_back(1);

    DoSearchMinGamiltonCycle(data, 0, 0, data.lowerBound);
    if (data.upperBound == INT_MAX) {
        cout << "Гамильтонов цикл не найден." << endl;
    } else {
        cout << "Минимальный вес цикла: " << data.upperBound << endl;
        cout << "Маршрут: ";
        for (size_t i = 0; i < data.bestGamiltonPath.size(); i++) {
            cout << "v" << data.bestGamiltonPath[i] << " -> ";
        }
        cout << "v" << data.bestGamiltonPath[0] << endl;
    }
}

void PrintGraph(const vector<vector<int>>& matrix, int size) {
    cout << "\nСписок смежных вершин:" << endl;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] != -1) {
                cout << "v" << i + 1 << " (" << matrix[i][j] << ") v" << j + 1 << "; ";
            }
        }
        cout << endl;
    }
}

int main() {
    SearchingContext searchingData;
    cout << "Введите количество узлов графа: ";
    cin >> searchingData.MatrixSize;

    if (searchingData.MatrixSize < 3) {
        cout << "Для гамильтонова цикла нужно минимум 3 вершины" << endl;
        return 0;
    }

    InitAdjacencyMatrix(searchingData.AdjacencyMatrix, searchingData.MatrixSize);

    cout << "Вводите ребра (-1 - чтобы закончить ввод)" << endl;
    int v1, v2, weight;
    while (true) {
        cout << "--" << endl;
        cout << "Вершина 1: ";
        cin >> v1;
        if (v1 == -1) break;

        cout << "Вершина 2: ";
        cin >> v2;
        if (v2 == -1) break;

        cout << "Вес: ";
        cin >> weight;
        if (weight == -1) break;

        if (v1 >= 1 && v1 <= searchingData.MatrixSize && 
           v2 >= 1 && 
           v2 <= searchingData.MatrixSize) 
        {
            AddAdjVertexToMatrix(searchingData.AdjacencyMatrix, v1, v2, weight);
        } else {
            cout << "Ошибка: номера от 1 до " << searchingData.MatrixSize << endl;
        }
    }

    PrintGraph(searchingData.AdjacencyMatrix, searchingData.MatrixSize);

    cout << "\n--- Все гамильтоновы циклы ---" << endl;
    FindGamiltonCycles(searchingData);

    SearchMinGamiltonCycle(searchingData);

    return 0;
}
