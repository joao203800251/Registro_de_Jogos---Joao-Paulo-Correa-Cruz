#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

#if __has_include(<filesystem>)
#include <filesystem>
namespace fs = std::filesystem;
#elif __has_include(<experimental/filesystem>)
#include <experimental/filesystem>
namespace fs = std::experimental::filesystem;
#else
#error "Compilador nao suporta <filesystem>!"
#endif

using namespace std;

// Estrutura dos dados
struct Jogo {
    int id;
    string nome;
    string genero;
    float preco;
};

// Caminhos fixos
const string PASTA_PRINCIPAL = "C:\\Users\\Aluno\\Desktop\\Registros de Jogos\\Registros de Jogos\\registro";
const string ARQUIVO_JOGOS = PASTA_PRINCIPAL + "\\jogos.txt";

// Funções auxiliares
void limparBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void verificarOuCriarPasta() {
    try {
        if (!fs::exists(PASTA_PRINCIPAL)) {
            fs::create_directories(PASTA_PRINCIPAL);
            cout << "[INFO] Pasta criada em: " << PASTA_PRINCIPAL << endl;
        }
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Erro ao criar pasta: " << e.what() << endl;
    }
}

// Verifica se arquivo está vazio
bool arquivoVazio() {
    ifstream arq(ARQUIVO_JOGOS, ios::ate);
    return arq.tellg() == 0;
}

// Escreve cabeçalho da tabela no arquivo
void escreverCabecalhoTabela(ofstream& arquivo) {
    arquivo << "+----+----------------------+---------------+----------+\n";
    arquivo << "| ID | Nome                 | Genero        | Preco(R$)|\n";
    arquivo << "+----+----------------------+---------------+----------+\n";
}

// Retorna próximo ID disponível
int obterProximoID() {
    ifstream arquivo(ARQUIVO_JOGOS);
    if (!arquivo.is_open()) return 1;

    string linha;
    int ultimoID = 0;

    while (getline(arquivo, linha)) {
        if (linha.find('|') != string::npos) continue; // Pula linhas de tabela
        if (linha.find_first_not_of(" +-\r\n") == string::npos) continue;
        try {
            int id = stoi(linha.substr(2, 3));
            if (id > ultimoID) ultimoID = id;
        }
        catch (...) {}
    }
    return ultimoID + 1;
}

// Cadastrar Jogo
void cadastrarJogo() {
    verificarOuCriarPasta();
    ofstream arquivo(ARQUIVO_JOGOS, ios::app);
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir o arquivo!" << endl;
        return;
    }

    Jogo j;
    j.id = obterProximoID();

    cout << "\n=== Cadastro de Jogo ===\n";
    cout << "Nome do jogo: ";
    limparBuffer();
    getline(cin, j.nome);
    cout << "Genero: ";
    getline(cin, j.genero);
    cout << "Preco (R$): ";
    cin >> j.preco;

    if (arquivoVazio()) {
        escreverCabecalhoTabela(arquivo);
    }

    arquivo << "| " << left << setw(2) << j.id << " | "
        << setw(20) << left << j.nome.substr(0, 20) << " | "
        << setw(13) << left << j.genero.substr(0, 13) << " | "
        << setw(8) << fixed << setprecision(2) << j.preco << " |\n";

    arquivo.close();
    cout << "\n[JOGO CADASTRADO] ID: " << j.id << endl;
}

// Listar Jogos
void listarJogos() {
    verificarOuCriarPasta();
    ifstream arquivo(ARQUIVO_JOGOS);
    if (!arquivo.is_open()) {
        cout << "Nenhum jogo cadastrado." << endl;
        return;
    }

    cout << "\n=== Lista de Jogos (tabela) ===\n";
    string linha;
    while (getline(arquivo, linha)) {
        cout << linha << endl;
    }
    arquivo.close();
}

// Ver Jogo por ID
void verJogoPorID() {
    verificarOuCriarPasta();
    ifstream arquivo(ARQUIVO_JOGOS);
    if (!arquivo.is_open()) {
        cout << "Nenhum jogo cadastrado." << endl;
        return;
    }

    int idBuscar;
    cout << "\nDigite o ID do jogo: ";
    cin >> idBuscar;

    string linha;
    bool encontrado = false;
    while (getline(arquivo, linha)) {
        if (linha.empty() || linha.find('|') == string::npos) continue;

        int id;
        try { id = stoi(linha.substr(2, 2)); }
        catch (...) { continue; }
        if (id == idBuscar) {
            string nome = linha.substr(7, 20);
            string genero = linha.substr(30, 13);
            string preco = linha.substr(46, 8);
            cout << "\n=== Detalhes do Jogo ===\n";
            cout << "ID: " << id << "\nNome: " << nome
                << "\nGenero: " << genero
                << "\nPreco: R$ " << preco << endl;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "Jogo nao encontrado.\n";
    arquivo.close();
}

// Remover Jogo
void removerJogo() {
    verificarOuCriarPasta();
    ifstream arquivo(ARQUIVO_JOGOS);
    if (!arquivo.is_open()) {
        cout << "Nenhum jogo cadastrado." << endl;
        return;
    }

    int idRemover;
    cout << "\nDigite o ID do jogo que deseja remover: ";
    cin >> idRemover;

    ofstream temp(PASTA_PRINCIPAL + "\\temp.txt");
    string linha;
    bool encontrado = false;

    while (getline(arquivo, linha)) {
        if (linha.empty()) { temp << endl; continue; }
        if (linha.find('|') == string::npos) { temp << linha << endl; continue; }

        int id;
        try { id = stoi(linha.substr(2, 2)); }
        catch (...) { temp << linha << endl; continue; }
        if (id != idRemover) temp << linha << endl;
        else encontrado = true;
    }

    arquivo.close();
    temp.close();
    fs::remove(ARQUIVO_JOGOS);
    fs::rename(PASTA_PRINCIPAL + "\\temp.txt", ARQUIVO_JOGOS);

    if (encontrado) cout << "Jogo removido com sucesso!\n";
    else cout << "ID nao encontrado.\n";
}

// Menu Principal
int main() {
    int opcao;
    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Cadastrar jogo\n";
        cout << "2. Listar jogos\n";
        cout << "3. Ver jogo por ID\n";
        cout << "4. Remover jogo\n";
        cout << "5. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
        case 1: cadastrarJogo(); break;
        case 2: listarJogos(); break;
        case 3: verJogoPorID(); break;
        case 4: removerJogo(); break;
        case 5: cout << "Saindo...\n"; break;
        default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 5);

    return 0;
}
