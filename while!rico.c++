//Projeto feito por Daniel Mota de Souza e Marcella de Oliveira 
#include <iostream>
using namespace std;
const int MAX_VERTICES = 10;

class TabelaHash {
  private:
    static const int MAX = 10;

    struct No {
        int chave;
        string valor;
        No* prox;
    };

    No* tabelaHash[MAX];

    int funcaoHash(int chave) {
        return chave % MAX;
    }

  public:
    TabelaHash() {
        for (int i = 0; i < MAX; i++) {
            tabelaHash[i] = NULL;
        }
    }

    void inserir(int chave, string valor) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                temp->valor = valor;
                return;
            }
            temp = temp->prox;
        }
        No* novo = new No;
        novo->chave = chave;
        novo->valor = valor;
        novo->prox = tabelaHash[posicao];
        tabelaHash[posicao] = novo;
    }

    string buscar(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->valor;
            }
            temp = temp->prox;
        }
        return "Não encontrado";
    }

    void remover(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        No* ant = NULL;
        while (temp != NULL) {
            if (temp->chave == chave) {
                if (ant == NULL) {
                    tabelaHash[posicao] = temp->prox;
                } else {
                    ant->prox = temp->prox;
                }
                delete temp;
                return;
            }
            ant = temp;
            temp = temp->prox;
        }
    }

    void mostrarTabela() {
        for (int i = 0; i < MAX; i++) {
            cout << i << " --> ";
            No* temp = tabelaHash[i];
            while (temp != NULL) {
                cout << "(" << temp->chave << ", " << temp->valor << ") ";
                temp = temp->prox;
            }
            cout << endl;
        }
    }
};
class Grafo {
  private:
    int numVertices;                          
    int matrizAdj[MAX_VERTICES][MAX_VERTICES]; //Alterar para string (aqui e nos métodos abaixo)
    string vertices[MAX_VERTICES];               

  public:
    Grafo(int n, string nomes[]) {
        if (n > MAX_VERTICES) {
            numVertices = MAX_VERTICES;
        } else {
            numVertices = n;
        }

        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                matrizAdj[i][j] = 0;
            }
        }

        for (int i = 0; i < numVertices; i++) {
            vertices[i] = nomes[i];
        }
    }

    void adicionarAresta(int v1, int v2, int peso) { //Trocar o peso pelo placar (string)
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices && peso > 0) {
            matrizAdj[v1][v2] = peso;
            matrizAdj[v2][v1] = peso; //Como existe jogo de ida e jogo de volta, o grafo é direcionado, portanto, remover esta linha
        }
    }

    void mostrarMatriz() { 
        cout << "\nMatriz de Adjacências:" << endl;

        cout << "       ";
        for (int j = 0; j < numVertices; j++) {
            cout << vertices[j] << "   ";
        }
        cout << endl;

        for (int i = 0; i < numVertices; i++) {
            cout << vertices[i] << "  ";
            for (int j = 0; j < numVertices; j++) {
                cout << "  " << matrizAdj[i][j] << "  ";
            }
            cout << endl;
        }
    }

    void mostrarVertices() {
        cout << "\nVértices:" << endl;
        for (int i = 0; i < numVertices; i++) {
            cout << i << " -> " << vertices[i] << endl;
        }
    }

    int pesoAresta(int v1, int v2) { //Alterar para retornar o placar (string)
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices) {
            return matrizAdj[v1][v2];
        }
        return -1; //não encontrado
    }

    int indiceVertice(string nome) {
        for (int i = 0; i < numVertices; i++) {
            if (vertices[i] == nome) {
                return i;
            }
        }
        return -1; //não encontrado
    }

    int grauVertice(int indice) { 
        if (indice < 0 || indice >= numVertices) {
            return -1;
        }

        int grau = 0;
        for (int j = 0; j < numVertices; j++) {
            if (matrizAdj[indice][j] > 0) {
                grau++;
            }
        }
        return grau;
    }
};

int main()
{
    cout << "Bem vindo ao jogo while(!rico)! , escolha a dificuldade do seu jogo:" << endl;
    

    return 0;
}