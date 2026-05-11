#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Astronauta {
public:
    string cpf, nome;
    int idade;
    bool vivo;
    bool disponivel;
    vector<int> voosQueParticipou;

    Astronauta(string c, int idad, string n) {
        cpf = c;
        idade = idad;
        nome = n;
        vivo = true;
        disponivel = true;
    }
};

enum EstadoVoo {
    PLANEJADO,
    EM_CURSO,
    SUCESSO,
    EXPLODIDO
};

class Voo {
public:
    int codigo;
    vector<string> passageirosCPFs;
    EstadoVoo estado;

    Voo(int c) {
        codigo = c;
        estado = PLANEJADO;
    }
};


vector<Astronauta> listaAstronautas;
vector<Voo> listaVoos;


Astronauta* acharAstronauta(string cpf) {
    for (int i = 0; i < (int)listaAstronautas.size(); i++) {
        if (listaAstronautas[i].cpf == cpf)
            return &listaAstronautas[i];
    }
    return nullptr;
}

Voo* acharVoo(int codigo) {
    for (int i = 0; i < (int)listaVoos.size(); i++) {
        if (listaVoos[i].codigo == codigo)
            return &listaVoos[i];
    }
    return nullptr;
}

void cadastrarAstronauta() {
    string cpf, nome;
    int idade;
    cin >> cpf >> idade;
    getline(cin >> ws, nome);

    if (acharAstronauta(cpf)) {
        cout << "Erro: CPF " << cpf << " ja cadastrado." << endl;
        return;
    }
    listaAstronautas.push_back(Astronauta(cpf, idade, nome));
    cout << "Astronauta cadastrado com sucesso." << endl;
}

void cadastrarVoo() {
    int codigo;
    cin >> codigo;
    if (acharVoo(codigo)) {
        cout << "Erro: Voo " << codigo << " ja existe." << endl;
        return;
    }
    listaVoos.push_back(Voo(codigo));
    cout << "Voo cadastrado com sucesso." << endl;
}

void adicionarAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;

    Astronauta* a = acharAstronauta(cpf);
    Voo* v = acharVoo(codigo);

    if (!a) { cout << "Erro: Astronauta nao encontrado." << endl; return; }
    if (!v) { cout << "Erro: Voo nao encontrado." << endl; return; }
    if (v->estado != PLANEJADO) { cout << "Erro: Voo nao esta planejado." << endl; return; }
    if (!a->vivo) { cout << "Erro: Astronauta esta morto." << endl; return; }

    for (string p : v->passageirosCPFs) {
        if (p == cpf) {
            cout << "Erro: Astronauta ja esta no voo." << endl;
            return;
        }
    }

    v->passageirosCPFs.push_back(cpf);
    cout << "Astronauta adicionado ao voo." << endl;
}

void removerAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;

    Astronauta* a = acharAstronauta(cpf);
    if (!a) { cout << "Erro: Astronauta nao encontrado." << endl; return; }

    Voo* v = acharVoo(codigo);
    if (!v) { cout << "Erro: Voo nao encontrado." << endl; return; }
    if (v->estado != PLANEJADO) { cout << "Erro: Voo nao esta planejado." << endl; return; }

    for (int i = 0; i < (int)v->passageirosCPFs.size(); i++) {
        if (v->passageirosCPFs[i] == cpf) {
            v->passageirosCPFs.erase(v->passageirosCPFs.begin() + i);
            cout << "Astronauta removido do voo." << endl;
            return;
        }
    }
    cout << "Erro: Astronauta nao esta no voo." << endl;
}

void lancarVoo() {
    int codigo;
    cin >> codigo;
    Voo* v = acharVoo(codigo);

    if (!v) { cout << "Erro: Voo nao encontrado." << endl; return; }
    if (v->estado != PLANEJADO) { cout << "Erro: Voo nao esta planejado." << endl; return; }
    if (v->passageirosCPFs.empty()) { cout << "Erro: Voo sem astronautas." << endl; return; }

    for (string cpf : v->passageirosCPFs) {
        Astronauta* a = acharAstronauta(cpf);
        if (!a->vivo) { cout << "Erro: Astronauta " << a->nome << " esta morto." << endl; return; }
        if (!a->disponivel) { cout << "Erro: Astronauta " << a->nome << " indisponivel." << endl; return; }
    }

    v->estado = EM_CURSO;
    for (string cpf : v->passageirosCPFs) {
        Astronauta* a = acharAstronauta(cpf);
        a->disponivel = false;
        a->voosQueParticipou.push_back(v->codigo);
    }
    cout << "Voo lancado com sucesso." << endl;
}

void finalizar(bool explodiu) {
    int codigo;
    cin >> codigo;
    Voo* v = acharVoo(codigo);

    if (!v) { cout << "Erro: Voo nao encontrado." << endl; return; }
    if (v->estado != EM_CURSO) { cout << "Erro: Voo nao esta em curso." << endl; return; }

    if (explodiu) {
        v->estado = EXPLODIDO;
        for (string cpf : v->passageirosCPFs) {
            Astronauta* a = acharAstronauta(cpf);
            if (a) { a->vivo = false; a->disponivel = false; }
        }
        cout << "Voo finalizado com explosao." << endl;
    } else {
        v->estado = SUCESSO;
        for (string cpf : v->passageirosCPFs) {
            Astronauta* a = acharAstronauta(cpf);
            if (a) a->disponivel = true;
        }
        cout << "Voo finalizado com sucesso." << endl;
    }
}

void listarVoos() {
    EstadoVoo tipos[] = {PLANEJADO, EM_CURSO, SUCESSO, EXPLODIDO};

    string nomes[] = {
        "planejado",
        "em curso",
        "finalizado com sucesso",
        "finalizado com explosao"
    };

    string grupos[] = {
        "planejados",
        "em curso",
        "finalizados com sucesso",
        "finalizados com explosao"
    };

    for (int i = 0; i < 4; i++) {
        cout << "Voos " << grupos[i] << ":" << endl;
        for (auto& v : listaVoos) {
            if (v.estado == tipos[i]) {
                cout << "Codigo: " << v.codigo << endl;
                cout << "Estado: " << nomes[i] << endl;
                cout << "Astronautas:" << endl;
                for (string cpf : v.passageirosCPFs) {
                    Astronauta* a = acharAstronauta(cpf);
                    if (a) cout << "  " << a->cpf << " - " << a->nome << endl;
                }
            }
        }
        cout << endl;
    }
}

void listarMortos() {
    cout << "Astronautas mortos:" << endl;
    bool temMorto = false;
    for (auto& a : listaAstronautas) {
        if (!a.vivo) {
            temMorto = true;
            cout << "CPF: " << a.cpf << endl;
            cout << "Nome: " << a.nome << endl;
            cout << "Voos participados: ";
            for (int cod : a.voosQueParticipou) cout << cod << " ";
            cout << endl << endl;
        }
    }
    if (!temMorto) cout << "Nenhum astronauta morto." << endl;
}


int main() {
    string comando;
    while (cin >> comando && comando != "FIM") {
        if (comando == "CADASTRAR_ASTRONAUTA") cadastrarAstronauta();
        else if (comando == "CADASTRAR_VOO") cadastrarVoo();
        else if (comando == "ADICIONAR_ASTRONAUTA") adicionarAstronauta();
        else if (comando == "REMOVER_ASTRONAUTA") removerAstronauta();
        else if (comando == "LANCAR_VOO") lancarVoo();
        else if (comando == "EXPLODIR_VOO") finalizar(true);
        else if (comando == "FINALIZAR_VOO") finalizar(false);
        else if (comando == "LISTAR_VOOS") listarVoos();
        else if (comando == "LISTAR_MORTOS") listarMortos();
        else cout << "Comando invalido." << endl;
    }
    return 0;
}
