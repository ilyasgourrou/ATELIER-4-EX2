#include <iostream>
#include <string>
#include <vector>
using namespace std;


    //Classe client

class Client {
private:
    string nom;
    string CIN;
    int idClient;

public:
    Client(string nom, string CIN, int idClient)
        : nom(nom), CIN(CIN), idClient(idClient) {
    }
    friend class CompteBancaire;

    void afficherInfos() const {
        cout << "Client: " << nom << " - CIN: " << CIN
            << " - ID: " << idClient << endl;
    }

    // Donne l" autorisation certaines classes a acceder aux infos privees
    friend class AgentBancaire;
    friend class Banque;
};


   // Classe compte bancaire

class CompteBancaire {
private:
    string numeroCompte;
    double solde;
    string codeSecret;
    Client* proprietaire;

public:
    CompteBancaire(string num, double soldeInit, string code, Client* prop)
        : numeroCompte(num), solde(soldeInit), codeSecret(code), proprietaire(prop) {
    }

    // Depot d'argent
    void deposer(double montant) {
        if (montant > 0) {
            solde += montant;
            cout << "Depot de " << montant << " effectue sur le compte " << numeroCompte << endl;
        }
    }

    // Retrait d"argent

    bool retirer(double montant) {
        if (montant > solde) {
            cout << "Solde insuffisant pour le compte " << numeroCompte << endl;
            return false;
        }
        solde -= montant;
        cout << "Retrait de " << montant << " effectue sur le compte " << numeroCompte << endl;
        return true;
    }

    void afficherInfosPublic() const {
        cout << "Compte Num :   " << numeroCompte
            << " - Solde: " << solde << " DH"
            << " - Titulaire: " << proprietaire->nom << endl;
    }

    // donc seules ces classes peuvent voir le code secret ou modifier directement
    friend class AgentBancaire;
    friend class Banque;
};


   // Classe AgentBancaire

class AgentBancaire {
private:
    string nomAgent;
    string identifiant;

public:
    AgentBancaire(string nom, string id) : nomAgent(nom), identifiant(id) {}

    void consulterCodeSecret(const CompteBancaire& compte) const {
        cout << "Agent " << nomAgent << " Code secret du compte "
            << compte.numeroCompte << " : " << compte.codeSecret << endl;
    }

    void transfert(CompteBancaire& source, CompteBancaire& destination, double montant) const {
        cout << "Agent " << nomAgent << " Transfert de " << montant
            << " Dh de " << source.numeroCompte << " vers " << destination.numeroCompte << endl;
        if (source.retirer(montant))
            destination.deposer(montant);
    }
};


   // Classe Banque

class Banque {
private:
    string nomBanque;
    vector<Client*> clients;
    vector<CompteBancaire*> comptes;

public:
    Banque(string nom) : nomBanque(nom) {}

    void ajouterClient(Client* c) { clients.push_back(c); }
    void ajouterCompte(CompteBancaire* c) { comptes.push_back(c); }

    void afficherComptes() const {
        cout << "*** Comptes enregistres dans la banque " << nomBanque << " ***" << endl;
        for (auto c : comptes)
            c->afficherInfosPublic();
    }

    // Rapport interne (audit)


    void rapportAudit() const {
        cout << "\n*** RAPPORT D'AUDIT INTERNE ***" << endl;
        for (auto c : comptes) {
            cout << "Compte: " << c->numeroCompte
                << " - Titulaire: " << c->proprietaire->nom
                << " - CIN: " << c->proprietaire->CIN
                << " - Solde: " << c->solde
                << " - Code secret: " << c->codeSecret << endl;
        }
    }
};


int main() {
    // Creation de la banque
    Banque banque("Barid Banque");

    // Creation de clients
    Client c1("Ali  Omar", "UB12345", 1);
    Client c2("Sara  Fassi", "DF98765", 2);

    // Creation de comptes
    CompteBancaire compte1("CP001", 500.0, "1234", &c1);
    CompteBancaire compte2("CP002", 18000.0, "5678", &c2);

    // Ajout à la banque
    banque.ajouterClient(&c1);
    banque.ajouterClient(&c2);
    banque.ajouterCompte(&compte1);
    banque.ajouterCompte(&compte2);

    // Creation d’un agent
    AgentBancaire agent("Ilyas", "AG001");

    // Operations
    compte1.deposer(1500);
    compte2.retirer(1000);

    agent.transfert(compte1, compte2, 2000);
    agent.consulterCodeSecret(compte1);

    cout << endl;
    banque.afficherComptes();

    // Audit interne
    banque.rapportAudit();

    return 0;
}
