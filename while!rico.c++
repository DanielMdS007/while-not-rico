//Projeto feito por Daniel Mota de Souza e Marcella de Oliveira 
#include <iostream>
using namespace std;
const int MAX_VERTICES = 10;

class TabelaHash {
  private:
    static const int MAX = 10;

    struct No {
        //pergunta = guarada a pergunta , valor resposta é o quanto que a questão da de dinheiro, dificuldade é o nível da pergunta(de 1 a 3)
        int chave;
        string pergunta;
        char resposta; // 'a', 'b', 'c', 'd'
        int tipo_pergunta;// 1 = código faltando, 2 = pergunta de conceito, 3= pergunta de usos de software
        int dificuldade;// Questões fáceis (1)valem 10.000, médias (2) 50.000 e difíceis (3) 100.000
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

    void inserir(int chave, string pergunta, char resposta, int tipo_pergunta, int dificuldade) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                temp->pergunta = pergunta;
                temp->resposta = resposta;
                temp->tipo_pergunta = tipo_pergunta;
                temp->dificuldade = dificuldade;
                return;
            }
            temp = temp->prox;
        }
        No* novo = new No;
        novo->chave = chave;
        novo->pergunta = pergunta;
        novo->resposta = resposta;
        novo->tipo_pergunta = tipo_pergunta;   
        novo->dificuldade = dificuldade;
        novo->prox = tabelaHash[posicao];
        tabelaHash[posicao] = novo;
    }
 
    string buscarPergunta(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->pergunta;
            }
            temp = temp->prox;
        }
        return "Não encontrado";
    }

    int buscarTipo(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->tipo_pergunta;
            }
            temp = temp->prox;
        }
        return -1;
    }
    int buscarDificuldade(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->dificuldade;
            }
            temp = temp->prox;
        }
        return -1;
    }
    int buscarResposta(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->resposta;
            }
            temp = temp->prox;
        }
        return -1;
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
                cout << "(" << temp->chave << ", " << temp->pergunta << ") ";
                temp = temp->prox;
            }
            cout << endl;
        }
    }
};
class Grafo {
  private:
    int numVertices;                          
    int matrizAdj[MAX_VERTICES][MAX_VERTICES]; 
    int vertices[MAX_VERTICES];               

  public:
    Grafo(int n, int perguntas[]) {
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
            vertices[i] = perguntas[i];
        }
    }

    void adicionarAresta(int v1, int v2, int peso) { //peso vai ser a dificuldade da pergunta, se ele acertar, ele ganha o valor baseado na dificuldade
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices && peso > 0) {
            matrizAdj[v1][v2] = peso;
        //    matrizAdj[v2][v1] = peso; //Como existe jogo de ida e jogo de volta, o grafo é direcionado, portanto, remover esta linha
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
    //funcao para escolher o próximo caminho baseado na resposta do jogador
    int escolhaCaminho(int pergunt_atual, bool acertou) {
        int i_maior = 0, i_menor = 99;
        int p_dificil , p_facil;
        for (int i = 0; i < MAX_VERTICES; i++) {
            if(matrizAdj[pergunt_atual][i] > 0){
                if(matrizAdj[pergunt_atual][i] > i_maior){
                    i_maior = matrizAdj[pergunt_atual][i];
                    cout<<"i_maior: "<< i_maior << endl;
                    p_dificil = i;
                    cout<<"p_dificil: "<< p_dificil << endl;
                }
                if(matrizAdj[pergunt_atual][i] < i_menor){
                    i_menor = matrizAdj[pergunt_atual][i];
                    cout<<"i_menor: "<< i_menor << endl;
                    p_facil = i;
                    cout<<"p_facil: "<< p_facil << endl;

                }
                
            }
        }
        if(acertou){
            cout<<"Escolhendo pergunta dificil: "<< p_dificil << endl;
            return p_dificil ;
        }else{
            cout<<"Escolhendo pergunta facil: "<< p_facil << endl;
            return p_facil ;
        }
    }

    int pesoAresta(int v1, int v2) { //Alterar para retornar o placar (string)
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices) {
            return matrizAdj[v1][v2];
        }
        return -1; //não encontrado
    }

    int indiceVertice(int pergunta) {
        for (int i = 0; i < numVertices; i++) {
            if (vertices[i] == pergunta) {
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
    TabelaHash perguntas;
    //perguntas.inserir(ID, "texto formatado com \\n certinho", 'resposta', tipo, dificuldade);

    perguntas.inserir(1, "Considerando o código em SQL a seguir, complete a consulta para selecionar apenas os produtos com preço maior que 100:\n\nSELECT nome, preco\nFROM produtos\nWHERE _______________;\n\nAlternativas:\n\na) preco > 100\nb) preco < 100\nc) nome > 100\nd) preco = 100", 'a', 1, 1);
    perguntas.inserir(2, "O código em C++ deve empilhar um novo elemento no topo da pilha. Há um X faltando que precisa ser substituído pela opção correta.\n\n#include <iostream>\nusing namespace std;\n\nint main() {\n    int pilha[5];\n    int topo = -1;\n\n    int valor = 10;\n\n    if (topo < 4) {\n        topo++;\n        X;\n        cout << \"Elemento empilhado: \" << valor;\n    } else {\n        cout << \"Pilha cheia!\";\n    }\n}\n\nA) pilha[topo] = valor;\nB) topo = pilha[valor];\nC) valor = pilha[topo];\nD) pilha[valor] = topo;\nE) topo = valor;", 'A', 1, 2);
    perguntas.inserir(3, "Qual das opções abaixo **representa um dos principais valores do Manifesto Ágil**?\n\nA) Processos e ferramentas acima de indivíduos e interações.\nB) Seguir um plano acima de responder a mudanças.\nC) Contrato rígido com o cliente acima de colaboração.\nD) Indivíduos e interações acima de processos e ferramentas.\nE) Documentação completa acima de software em funcionamento.", 'D', 2, 1);
    //lista com o numero de perguntas e id
    int num_perguntas[15] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};

    Grafo caminho(15,num_perguntas);
    //caminho.adicionarAresta(pergunta1, pergunta2, dificuldade da próxima pergunta);
    caminho.adicionarAresta(1, 2, 2);//da pergunta 1 para a 2, a dificuldade da próxima pergunta é 2
    caminho.adicionarAresta(1, 3, 1);


    string nome;
    cout << "Bem vindo ao jogo while(!rico)! \nPara comerçar, digite seu nome:" << endl;
    cin >> nome;
    cout << "Olá " << nome << "! Aperte enter para começar." << endl;
    cin.ignore();
    cin.get();

    //deverar guardar o dinheiro armazenado do jogador, a cada pergunta correta, ele ganha um multiplicador para aumentar o quanto ele vai receber de uma questatão, a cada questão acertada é +0.5 no multiplicador
    // exemplo: se a questão vale 10.000 mas ele já acertou 2 questões, ele vai ganhar ele 10.000 * 2.0 = 20.000  e assim por diante
    //Variáveis que vai guardar o estado do jogo
    int p_atual = 1; //pergunta atual
    int rodada = 1;
    char resposta;
    float multiplicador = 1;
    float dinheiro = 0;
    bool rico = false, resposta_certa = false;
    while(!rico){
        cout << "\n------------------------" << endl;
        cout << "Rodada Atual: " << rodada << endl;


        // sistema para checar o tipo de pergunta
        if(perguntas.buscarTipo(p_atual) == 1){
            cout << "Tipo de pergunta: Código faltando" << endl;
        }else if(perguntas.buscarTipo(p_atual) == 2){
            cout << "Tipo de pergunta: Pergunta de conceito" << endl;
        }else if(perguntas.buscarTipo(p_atual) == 3){
            cout << "Tipo de pergunta: Pergunta de usos de software" << endl;
        }
        if(perguntas.buscarDificuldade(p_atual) == 1){
            cout << "Dificuldade: Fácil (10.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 10000 * multiplicador << endl;
        }else if(perguntas.buscarDificuldade(p_atual) == 2){
            cout << "Dificuldade: Média (50.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 50000 * multiplicador << endl;
        }else if(perguntas.buscarDificuldade(p_atual) == 3){
            cout << "Dificuldade: Difícil (100.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 100000 * multiplicador << endl;
        }
        cout << perguntas.buscarPergunta(p_atual) << endl;

        cin >> resposta;
        resposta  = tolower(resposta); //converter para minúscula para facilitar a comparação

        if(resposta == perguntas.buscarResposta(p_atual) ){
            resposta_certa = true;
            cout << "Certa Reposta!" << endl;
            //adicionar dinheiro baseado na dificuldade e multiplicador
            if(perguntas.buscarDificuldade(p_atual) == 1){
                dinheiro += 10000 * multiplicador;
            }else if(perguntas.buscarDificuldade(p_atual) == 2){
                dinheiro += 50000 * multiplicador;
            }else if(perguntas.buscarDificuldade(p_atual) == 3){
                dinheiro += 200000 * multiplicador;
            }
            cout << "Você agora tem R$" << dinheiro << endl;
            multiplicador += 0.5;
            cout << "Seu multiplicador agora é: " << multiplicador << endl;
            //avançar para a próxima pergunta mais dificil
            p_atual = caminho.escolhaCaminho(p_atual, resposta_certa);
           //avançar através das conexões do grafo

        }else{
            resposta_certa = false;
            cout << "Resposta Errada!" <<endl;
            //Tirar o  dinheiro baseado na dificuldade e resetar o multiplicador
            if(perguntas.buscarDificuldade(p_atual) == 1){
                dinheiro -= 10000 ;
            }else if(perguntas.buscarDificuldade(p_atual) == 2){
                dinheiro -= 50000 ;
            }else if(perguntas.buscarDificuldade(p_atual) == 3){
                dinheiro -= 200000 ;
            }
            cout << "Você agora tem R$" << dinheiro <<" e seu multiplicador foi resetado"<< endl;
            multiplicador = 1;
            //avançar para a próxima pergunta mais facil
            p_atual = caminho.escolhaCaminho(p_atual, resposta_certa);
           //avançar através das conexões do grafo

        }
        



        //finalizar o jogo
        if(dinheiro == 1000000){
            rico = true;
            cout << "Parabéns " << nome << "! Você alcançou 1.000.000 e se tornou rico!" << endl;

        }else rodada++;
    }
    return 0;
}