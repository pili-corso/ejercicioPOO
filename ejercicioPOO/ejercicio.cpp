#include <iostream>
#include <vector>
#include <string>
#include <fstream>   // <<<<<< para archivos
using namespace std;

// ================== CLASES ==================
class Paciente {
public:
    int id;
    string nombre;
    Paciente(int i, string n) : id(i), nombre(n) {}
};

class Odontologo {
public:
    int id;
    string nombre;
    Odontologo(int i, string n) : id(i), nombre(n) {}
};

class Administrativo {
public:
    int id;
    string nombre;
    Administrativo(int i, string n) : id(i), nombre(n) {}
};

class Consultorio {
public:
    int id;
    Consultorio(int i) : id(i) {}
};

class Practica {
public:
    int id;
    string nombre;
    Practica(int i, string n) : id(i), nombre(n) {}
};

class Turno {
public:
    string fechaHora;
    Paciente paciente;
    Odontologo odontologo;
    Administrativo admin;
    Consultorio consultorio;
    Practica practica;

    Turno(string fh, Paciente p, Odontologo o, Administrativo a, Consultorio c, Practica pr)
        : fechaHora(fh), paciente(p), odontologo(o), admin(a), consultorio(c), practica(pr) {
    }

    void mostrar() {
        cout << "Turno: " << fechaHora
            << " | Paciente: " << paciente.nombre
            << " | Odontologo: " << odontologo.nombre
            << " | Admin: " << admin.nombre
            << " | Consultorio: " << consultorio.id
            << " | Practica: " << practica.nombre
            << endl;
    }

    // Guardar turno en archivo
    void guardar(ofstream& out) {
        out << fechaHora << ";"
            << paciente.nombre << ";"
            << odontologo.nombre << ";"
            << admin.nombre << ";"
            << consultorio.id << ";"
            << practica.nombre << "\n";
    }
};

// ================== SISTEMA ==================
class Sistema {
    vector<Paciente> pacientes;
    vector<Odontologo> odontologos;
    vector<Administrativo> admins;
    vector<Consultorio> consultorios;
    vector<Practica> practicas;
    vector<Turno> turnos;

public:
    void agregarPaciente(Paciente p) { pacientes.push_back(p); }
    void agregarOdontologo(Odontologo o) { odontologos.push_back(o); }
    void agregarAdmin(Administrativo a) { admins.push_back(a); }
    void agregarConsultorio(Consultorio c) { consultorios.push_back(c); }
    void agregarPractica(Practica p) { practicas.push_back(p); }

    void agendarTurno(string fechaHora, int idPac, int idOdont, int idAdmin, int idCons, int idPrac) {
        Turno t(fechaHora, pacientes[idPac], odontologos[idOdont],
            admins[idAdmin], consultorios[idCons], practicas[idPrac]);
        turnos.push_back(t);
    }

    void mostrarTurnos() {
        for (auto& t : turnos) t.mostrar();
    }

    // Guardar todos los turnos en archivo
    void guardarTurnos(string nombreArchivo) {
        ofstream out(nombreArchivo);
        if (!out) {
            cout << "Error al abrir el archivo para guardar." << endl;
            return;
        }
        for (auto& t : turnos) t.guardar(out);
        out.close();
        cout << "Turnos guardados en " << nombreArchivo << endl;
    }
};

// ================== MAIN ==================
int main() {
    Sistema s;

    // Datos básicos
    s.agregarPaciente(Paciente(0, "Juan Perez"));
    s.agregarOdontologo(Odontologo(0, "Dra. Lopez"));
    s.agregarAdmin(Administrativo(0, "Carlos Admin"));
    for (int i = 0; i < 5; i++) s.agregarConsultorio(Consultorio(i + 1));
    s.agregarPractica(Practica(0, "Limpieza dental"));
    s.agregarPractica(Practica(1, "Control ortodoncia"));

    // Crear turnos
    s.agendarTurno("2025-09-26 10:00", 0, 0, 0, 0, 0);
    s.agendarTurno("2025-09-26 11:00", 0, 0, 0, 1, 1);

    // Mostrar agenda
    s.mostrarTurnos();

    // Guardar en archivo
    s.guardarTurnos("turnos.txt");

    return 0;
}

