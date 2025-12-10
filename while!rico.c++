//Projeto feito por Daniel Mota de Souza e Marcella de Oliveira 
#include <iostream>
using namespace std;
const int MAX_VERTICES = 15;

class TabelaHash {
  private:
    static const int MAX = 16;

    struct No {
        int chave;
        string tipo_pergunta;
        string pergunta;
        char resposta;
        int dificuldade;
        No* prox; 
    };

    No* tabelaHash[MAX];

    int funcaoHash(int chave) {
        return chave;
    }

  public:
    TabelaHash() {
        for (int i = 0; i < MAX; i++) {
            tabelaHash[i] = NULL;
        }
    }

    void inserir(int chave, string tipo_pergunta, int dificuldade, string pergunta, char resposta) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                temp->tipo_pergunta = tipo_pergunta;
                temp->pergunta = pergunta;
                temp->resposta = resposta;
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

    string buscarTipo(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->tipo_pergunta;
            }
            temp = temp->prox;
        }
        return "Não encontrado";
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
    
    char buscarResposta(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->resposta;
            }
            temp = temp->prox;
        }
        return '0';
    }
};

class ArvoreBinaria {
  private:
    struct No {
        int chave;
        No* esquerda; // se errar
        No* direita;  // se acertar
    };
    No* raiz;

  public:
    ArvoreBinaria() {
        raiz = NULL;
    }

    No* criarNo(int chave) {
        No* n = new No;
        n->chave = chave;
        n->esquerda = NULL;
        n->direita = NULL;
        return n;
    }
    
    void criarArvore() {
        //nivel 1
        raiz = criarNo(1);
        
        //nivel 2    
        raiz->direita = criarNo(3);   // acertou
        raiz->esquerda = criarNo(6);  // errou
        
        //nivel 3 
        raiz->direita->direita = criarNo(5);    // 1->3 acertou
        raiz->direita->esquerda = criarNo(7);   // 1->3 errou
        raiz->esquerda->direita = criarNo(13);  // 1->6 acertou
        raiz->esquerda->esquerda = criarNo(2);  // 1->6 errou
        
        //nivel 4
        raiz->direita->direita->esquerda = criarNo(9);  // 5 errou
        raiz->direita->direita->direita = criarNo(15);  // 5 acertou
        raiz->direita->esquerda->direita = criarNo(8);   // 7 acertou
        raiz->direita->esquerda->esquerda = criarNo(11); // 7 errou
        raiz->esquerda->direita->direita = criarNo(15);  // 13 acertou
        raiz->esquerda->direita->esquerda = criarNo(10); // 13 errou
        raiz->esquerda->esquerda->direita = criarNo(14);  // 2 acertou
        raiz->esquerda->esquerda->esquerda = criarNo(10); // 2 errou
        
        // nivel 5
        raiz->direita->direita->esquerda->direita = criarNo(15); // 9 acertou
        raiz->direita->direita->esquerda->esquerda = criarNo(6); // 9 errou
        raiz->direita->esquerda->esquerda->direita = criarNo(8); // 11 acertou
        raiz->direita->esquerda->esquerda->esquerda = criarNo(6); // 11 errou
        raiz->direita->esquerda->direita->direita = criarNo(15); // 8 acertou
        raiz->direita->esquerda->direita->esquerda = criarNo(10); // 8 errou
        raiz->direita->direita->direita->esquerda = criarNo(4); // 15 errou
        raiz->esquerda->direita->esquerda->direita = criarNo(4);   // 10 acertou
        raiz->esquerda->direita->esquerda->esquerda = criarNo(12); // 10 errou
        raiz->esquerda->esquerda->direita->direita = criarNo(15);  // 14 acertou
        raiz->esquerda->esquerda->direita->esquerda = criarNo(12); // 14 errou
    }
    
    int escolhaCaminho(int chave, bool acerto) {
        // Busca o nó com a chave atual
        No* noEncontrado = buscarNo(raiz, chave);
        
        // Se não encontrou o nó, retorna 0 (fim do jogo)
        if (noEncontrado == NULL) {
            return 0;
        }
        
        // Se acertou, vai para a direita
        if (acerto == true) {
            if (noEncontrado->direita != NULL) {
                return noEncontrado->direita->chave;
            }
        }
        
        // Se errou, vai para a esquerda
        if (acerto == false) {
            if (noEncontrado->esquerda != NULL) {
                return noEncontrado->esquerda->chave;
            }
        }
        
        // Não tem mais perguntas, fim do jogo
        return 0;
    }

  private:
    // Função auxiliar que busca um nó na árvore
    No* buscarNo(No* atual, int chave) {
        // Se chegou no final, não encontrou
        if (atual == NULL) {
            return NULL;
        }
        
        // Encontrou a chave!
        if (atual->chave == chave) {
            return atual;
        }
        
        // Procura no lado esquerdo
        No* esquerda = buscarNo(atual->esquerda, chave);
        if (esquerda != NULL) {
            return esquerda;
        }
        
        // Procura no lado direito
        return buscarNo(atual->direita, chave);
    }
};

int main()
{
    ArvoreBinaria arvorezinha; 
    TabelaHash perguntas;
    
    // perguntas de código
    perguntas.inserir(1, "COD", 1, "Considerando o código em SQL a seguir, complete a consulta para selecionar apenas os produtos com preço maior que 100:\n\nSELECT nome, preco\nFROM produtos\nWHERE _______________;\n\nAlternativas:\n\na) preco > 100\nb) preco < 100\nc) nome > 100\nd) preco = 100", 'A');
    perguntas.inserir(2, "COD", 1, "lista = [5, 10, 15, 20, 25]\nsoma = 0\nfor i in range(0, 3):\n    soma += lista[i]\nprint(soma)\n\nQual valor será exibido ao final da execução?\n\nA) 15\nB) 30\nC) 45\nD) 50\nE) 60", 'C');
    perguntas.inserir(3, "COD", 2, "O código em C++ deve empilhar um novo elemento no topo da pilha. Há um X faltando que precisa ser substituído pela opção correta.\n\n#include <iostream>\nusing namespace std;\n\nint main() {\n    int pilha[5];\n    int topo = -1;\n\n    int valor = 10;\n\n    if (topo < 4) {\n        topo++;\n        X;\n        cout << \"Elemento empilhado: \" << valor;\n    } else {\n        cout << \"Pilha cheia!\";\n    }\n}\n\nA) pilha[topo] = valor;\nB) topo = pilha[valor];\nC) valor = pilha[topo];\nD) pilha[valor] = topo;\nE) topo = valor;", 'A');
    perguntas.inserir(4, "COD", 2, "let count = 0;\nfor (let i = 0; i < 3; i++) {\n    for (let j = 2; j >= 0; j--) {\n        if (i === j) count += 2;\n        else count += 1;\n    }\n}\nconsole.log(count);\n\nQual o valor final de count?\n\nA) 9\nB) 10\nC) 11\nD) 12\nE) 13", 'D');
    perguntas.inserir(5, "COD", 3, "#include <iostream>\nusing namespace std;\n\nstruct Node {\n    int data;\n    Node* next;\n};\n\nbool buscar(Node* head, int x) {\n    Node* atual = head;\n    while (atual != nullptr) {\n        if (______________) // Complete a condição para encontrar o elemento\n            return true;\n        atual = atual->next;\n    }\n    return false;\n}\n\nAlternativas:\n\na) atual->data == x \nb) atual->next == x\nc) atual == x\nd) atual->data != x", 'A');

    // perguntas sobre conceitos
    perguntas.inserir(6, "CONC", 1, "Qual das opções abaixo **representa um dos principais valores do Manifesto Ágil**?\n\nA) Processos e ferramentas acima de indivíduos e interações.\nB) Seguir um plano acima de responder a mudanças.\nC) Contrato rígido com o cliente acima de colaboração.\nD) Indivíduos e interações acima de processos e ferramentas.\nE) Documentação completa acima de software em funcionamento.", 'D');
    perguntas.inserir(7, "CONC", 1, "Qual das opções abaixo representa a principal característica de uma fila (queue) em estruturas de dados?\n\nA) Inserção e remoção de elementos em qualquer posição.\nB) Último a entrar, primeiro a sair (LIFO).\nC) Primeiro a entrar, primeiro a sair (FIFO).\nD) Elementos ordenados automaticamente por valor.\nE) Todos os elementos ocupam posições fixas na memória.", 'C');
    perguntas.inserir(8, "CONC", 2, "Em programação orientada a objetos, qual das opções abaixo melhor descreve o conceito de polimorfismo?\n\nA) A capacidade de um objeto assumir diferentes formas ou comportamentos.\nB) A herança de atributos de uma classe pai para uma classe filha.\nC) A criação de objetos que não podem ser modificados.\nD) A ocultação dos detalhes internos de um objeto.\nE) A execução de métodos apenas em tempo de compilação.", 'A');
    perguntas.inserir(9, "CONC", 2, "Em linguagens de programação, qual das alternativas descreve corretamente uma função recursiva?\n\nA) Uma função que não retorna valores\nB) Uma função que chama a si mesma\nC) Uma função usada apenas para inicializar variáveis\nD) Uma função que só pode ser chamada uma vez\nE) Uma função que não aceita parâmetros.", 'B');
    perguntas.inserir(10, "CONC", 3, "Qual dos seguintes algoritmos é mais indicado para ordenar grandes volumes de dados de forma eficiente em tempo médio O(n log n)?\n\nA) Bubble Sort\nB) Selection Sort\nC) Quick Sort\nD) Insertion Sort\nE) Linear Search.", 'C');

    // perguntas sobre software
    perguntas.inserir(11, "SOFT", 1, "No uso do **GitHub**, qual é a **principal função de um pull request**?\n\nA) Criar um novo repositório remoto.\nB) Solicitar que suas alterações sejam revisadas e mescladas em outro branch.\nC) Clonar um repositório de outro usuário.\nD) Excluir um branch que não está sendo usado.\nE) Baixar o código mais recente do repositório remoto.", 'B');
    perguntas.inserir(12, "SOFT", 1, "No Git, qual comando é usado para baixar as alterações do repositório remoto e atualizar o branch local?\n\nA) git pull\nB) git clone\nC) git fetch\nD) git push\nE) git merge", 'A');
    perguntas.inserir(13, "SOFT", 2, "Qual a principal função de uma IDE (Integrated Development Environment)?\n\nA) Armazenar código em repositórios remotos.\nB) Fornecer um ambiente completo para escrever, depurar e testar código.\nC) Executar apenas scripts de banco de dados.\nD) Gerenciar versões de arquivos de texto.\nE) Criar apenas interfaces gráficas.", 'B');
    perguntas.inserir(14, "SOFT", 2, "Qual das opções representa um framework JavaScript popular para construção de interfaces web?\n\nA) Django\nB) Flask\nC) React\nD) PostgreSQL\nE) Git", 'C');
    perguntas.inserir(15, "SOFT", 3, "Em HTML5, qual elemento é mais adequado para conteúdo que deve ser identificado como rodapé do documento ou de uma seção?\n\nA) <footer>\nB) <aside>\nC) <main>\nD) <article>\nE) <section>", 'A');

    arvorezinha.criarArvore();

    string nome;
    cout << "Bem vindo ao jogo while(!rico)! \nPara começar, digite seu nome:" << endl;
    cin >> nome;
    cout << "Olá " << nome << "! Aperte enter para começar." << endl;
    cin.ignore();
    cin.get();

    int p_atual = 1; // Começa na pergunta 1 (raiz da árvore)
    int rodada = 1;
    int erros = 0;
    char resposta;
    float multiplicador = 1;
    float dinheiro = 0;
    bool rico = false;

    while(!rico) {
        cout << p_atual;
        cout << "\n------------------------" << endl;
        cout << "Rodada Atual: " << rodada << endl;

        // Mostra tipo de pergunta
        if(perguntas.buscarTipo(p_atual) == "COD") {
            cout << "Tipo de pergunta: Código faltando" << endl;
        } else if(perguntas.buscarTipo(p_atual) == "CONC") {
            cout << "Tipo de pergunta: Pergunta de conceito" << endl;
        } else if(perguntas.buscarTipo(p_atual) == "SOFT") {
            cout << "Tipo de pergunta: Pergunta de usos de software" << endl;
        }
        
        // Mostra dificuldade
        if(perguntas.buscarDificuldade(p_atual) == 1) {
            cout << "Dificuldade: Fácil (50.000)" << " Multiplicador por acertos: " << multiplicador << " Valor dessa rodada: " << 50000 * multiplicador << endl;
        } else if(perguntas.buscarDificuldade(p_atual) == 2) {
            cout << "Dificuldade: Média (150.000)" << " Multiplicador por acertos: " << multiplicador << " Valor dessa rodada: " << 150000 * multiplicador << endl;
        } else if(perguntas.buscarDificuldade(p_atual) == 3) {
            cout << "Dificuldade: Difícil (300.000)" << " Multiplicador por acertos: " << multiplicador << " Valor dessa rodada: " << 300000 * multiplicador << endl;
        }
        
        cout << perguntas.buscarPergunta(p_atual) << endl;

        cin >> resposta;
        resposta = toupper(resposta);
        cout << "\033[2J\033[1;1H";

        // Verifica se acertou
        if(resposta == perguntas.buscarResposta(p_atual)) {
            cout << "Certa Resposta!" << endl;
            
            // Adiciona dinheiro
            if(perguntas.buscarDificuldade(p_atual) == 1) {
                dinheiro += 50000 * multiplicador;
            } else if(perguntas.buscarDificuldade(p_atual) == 2) {
                dinheiro += 150000 * multiplicador;
            } else if(perguntas.buscarDificuldade(p_atual) == 3) {
                dinheiro += 300000 * multiplicador;
            }
            
            cout << "Você agora tem R$" << dinheiro << endl;
            multiplicador += 0.5;
            cout << "Seu multiplicador agora é: " << multiplicador << endl;
            
            // Vai para a próxima pergunta (direita = mais difícil)
            p_atual = arvorezinha.escolhaCaminho(p_atual, true);
            
            // Se não há mais perguntas, verifica se ficou milionário
            if(p_atual == 0) {
                if(dinheiro >= 1000000) {
                    cout << "\n🎉🎉🎉 PARABÉNS " << nome << "! 🎉🎉🎉" << endl;
                    cout << "Você completou todas as perguntas e alcançou R$" << dinheiro << "!" << endl;
                    cout << "VOCÊ ESTÁ MILIONÁRIO! 💰💰💰" << endl;
                } else {
                    cout << "\nVocê completou o jogo!" << endl;
                    cout << "Dinheiro final: R$" << dinheiro << endl;
                    cout << "Quase lá! Continue tentando para ser milionário!" << endl;
                }
                rico = true;
                break;
            }

        } else {
            cout << "Resposta Errada!" << endl;
            
            // Perde 30% do dinheiro (menos punição)
            dinheiro = dinheiro * 0.7;
            if(dinheiro < 0) dinheiro = 0; 

            cout << "Você agora tem R$" << dinheiro << " e seu multiplicador foi resetado" << endl;
            multiplicador = 1;
            
            // Vai para a próxima pergunta (esquerda = mais fácil)
            p_atual = arvorezinha.escolhaCaminho(p_atual, false);
            erros++;
            
            // Se não há mais perguntas após errar
            if(p_atual == 0) {
                cout << "\nFim das perguntas disponíveis!" << endl;
                cout << "Dinheiro final: R$" << dinheiro << endl;
                if(dinheiro >= 1000000) {
                    cout << "🎉 Parabéns! Você é milionário! 💰" << endl;
                    rico = true;
                }
                break;
            }
            
            // Jogo acaba após 3 erros
            if(erros > 2) {
                cout << "\nVocê perdeu =( \nSALDO FINAL: R$" << dinheiro << endl;
                break;
            }
        }
        
        // Verifica se ficou rico durante o jogo
        if(dinheiro >= 1000000) {
            rico = true;
            cout << "\n🎉🎉🎉 PARABÉNS " << nome << "! 🎉🎉🎉" << endl;
            cout << "Você alcançou R$" << dinheiro << " e se tornou MILIONÁRIO!" << endl;
            break;
        }
        
        // Continua para a próxima rodada
        rodada++;
    }
    
    return 0;
}