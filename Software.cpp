#include<iostream>
#include<conio.h>
#include<stdlib.h>
#include <string>
#include <locale.h>
#include <stdio.h>
#include <windows.h>
#include <vector>
#include <cstdlib>
#include <cstring>
using namespace std;
//estructura de la cola (Atencion al cliente)
struct nod {
    int dato;
    nod* sgt;
};

// Funciones de Atencion al cliente
void menuTurno();
void insertarCola(nod*&, nod*&, int&);//nuevo turno
void atender(nod*&, nod*&);//eliminar cola
bool cola_vacia(nod*);//se verificara si la cola esta vacia

//Inicia codigo para atencion al cliente y/o servicios
//cola
void menuTurno() {
	   // system("color 0b");
    int opc;
    nod* frente = NULL;
    nod* fin = NULL;
    int dat = 1; // Inicializamos dat en 1

    do {
    	system("color 01");
        cout << "\n\t\t||========================================||" << endl;
        cout << "\t\t||           Atencion al cliente          ||" << endl;
        cout << "\t\t||========================================||" << endl;
        cout << "\t\t||1.-Nuevo turno..........................||" << endl;
        cout << "\t\t||2.-Atender cliente......................||" << endl;
        cout << "\t\t||3.-Atras................................||" << endl;
        cout << "\t\t||========================================||" << endl;
        cout << "Inserte una opcion: ";
        cin >> opc;
        

        switch (opc) {
        case 1:
            insertarCola(frente, fin, dat);
            // Mostrar mensaje después de insertar el número
            cout << "\nSu turno es: " << dat - 1 << endl;
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
            break;
        case 2:
            atender(frente, fin);
            cout << "\nCliente atendido!" << endl;
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
            break;
        case 3:
            break;
        }
        system("cls"); // Limpia la pantalla
    } while (opc != 3);
}

// Funcion para insertar cliente en la cola
void insertarCola(nod*& frente, nod*& fin, int& n) {
    // Crear un nuevo nodo
    nod* nuevo_nodo = new nod();
    // Al nuevo nodo se le asigna el valor actual de n y luego se incrementa
    nuevo_nodo->dato = n++;
    nuevo_nodo->sgt = NULL;
    // Validar si la cola esta vacía
    if (cola_vacia(frente)) {
        frente = nuevo_nodo;
    } else {
        fin->sgt = nuevo_nodo;
    }
    fin = nuevo_nodo;
}

// Funcion para atender al cliente (eliminar el primer elemento de la cola)
void atender(nod*& frente, nod*& fin) {
    if (frente != NULL) {
        nod* aux = frente;
        if (frente == fin) {
            frente = NULL;
            fin = NULL;
        } else {
            frente = frente->sgt;
        }
        delete aux;
    }
}

// Funcion para determinar si la cola esta vacia
bool cola_vacia(nod* frente) {
    return (frente == NULL) ? true : false;
}
//Termina codigo de cola

//Inicia codigo para cola de Inventario principal
	//cola de prioridad
// Estructura del nodo de la Cola de prioridad
struct lib {
    string libro;
    int priori;
    struct lib* sgt;
};

// Estructura de la cola de prioridad
struct cola {
    lib* del;
    lib* atr;
};

// Función para crear un nuevo nodo en la cola de prioridad
struct lib* crearNodo(string libro, int pr) {
    struct lib* nuevoNodo = new struct lib;
    nuevoNodo->libro = libro;
    nuevoNodo->priori = pr;
    nuevoNodo->sgt = NULL;
    return nuevoNodo;
}

//búsqueda secuencial que devuelva un puntero al nodo del libro encontrado (o NULL si no se encuentra).
struct lib* buscarLibro(struct cola q, string libro) {
    struct lib* aux = q.del;
    while (aux != NULL) {
        if (aux->libro == libro) {
            return aux;
        }
        aux = aux->sgt;
    }
    return NULL;
}


// Función para encolar (insertar libro) un elemento en la cola
void encolar(struct cola& q, string valor, int priori) {
    struct lib* aux = crearNodo(valor, priori);
    aux->sgt = NULL;

    if (q.del == NULL) {
        q.del = aux;
    } else {
        (q.atr)->sgt = aux;
    }
    q.atr = aux;
}

// Función para mostrar la cola
void mostrarCola(struct cola q) {
    struct lib* aux = q.del;
    cout << "<\t\tLibro    |  Stante" << endl;
    cout << "\t\t---------------------" << endl;
    while (aux != NULL) {
        cout << "\t\t " << aux->libro << "     |     " << aux->priori << endl;
        aux = aux->sgt;
    }
}

// Función para ordenar la cola por prioridad (método de ordenamiento burbuja)
// Función para ordenar la cola por prioridad y alfabéticamente
void ordenarPrioridad(struct cola& q) {
    struct lib* aux1, * aux2;
    int p_aux;
    string c_aux;

    aux1 = q.del;

    while (aux1 != NULL) {
        aux2 = aux1->sgt;

        while (aux2 != NULL) {
            if (aux1->priori > aux2->priori || (aux1->priori == aux2->priori && aux1->libro > aux2->libro)) {
                p_aux = aux1->priori;
                c_aux = aux1->libro;

                aux1->priori = aux2->priori;
                aux1->libro = aux2->libro;

                aux2->priori = p_aux;
                aux2->libro = c_aux;
            }
            aux2 = aux2->sgt;
        }
        aux1 = aux1->sgt;
    }
}


// Función para encolar (insertar) un elemento en la cola y ordenar por prioridad
void insertar(struct cola& q, string libro, int pr) {
    encolar(q, libro, pr);
    ordenarPrioridad(q);
}

// Función para desencolar (eliminar libro) 
void desencolar(struct cola& q) {
    string libro;
    cout << "Ingrese el nombre del libro que desea eliminar: ";
    cin.ignore();
    getline(cin, libro);

    struct lib* libroAEliminar = buscarLibro(q, libro);

    if (libroAEliminar != NULL) {
        struct lib* temp = libroAEliminar;
        if (temp == q.del) {
            q.del = q.del->sgt;
        } else {
            struct lib* anterior = q.del;
            while (anterior->sgt != temp) {
                anterior = anterior->sgt;
            }
            anterior->sgt = temp->sgt;
        }
        delete temp;
        cout << "\n\n\tLibro eliminado...\n\n";
    } else {
        cout << "\n\n\tLibro no encontrado en el inventario...\n\n";
    }
}

// Función para ordenar alfabéticamente los libros en la cola (Selección directa)
void ordenarAlfabeticamente(struct cola& q) {
    struct lib* inicio = q.del;
    struct lib* fin = q.atr;

    for (struct lib* i = inicio; i != NULL; i = i->sgt) {
        struct lib* min = i;
        for (struct lib* j = i->sgt; j != NULL; j = j->sgt) {
            if (j->libro < min->libro) {
                min = j;
            }
        }
        if (min != i) {
            swap(min->libro, i->libro);
            swap(min->priori, i->priori);
        }
    }
}


// Función de búsqueda secuencial
struct lib* buscarLibroBinario(struct cola q, string libro) {
    // Ordenar alfabéticamente solo si la cola está vacía o no está ordenada
    if (q.del == NULL || (q.del != NULL && q.del->sgt != NULL && q.del->libro > q.del->sgt->libro)) {
        ordenarAlfabeticamente(q);
    }

    struct lib* aux = q.del;
    while (aux != NULL) {
        if (aux->libro == libro) {
            return aux;
        }
        aux = aux->sgt;
    }

    return NULL;
}



// Función para cambiar la prioridad de un elemento en la cola
void cambiarPrioridad(struct cola& q, string libro, int nuevaPrioridad) {
    struct lib* aux = q.del;
    bool encontrado = false;

    while (aux != NULL && !encontrado) {
        if (aux->libro == libro) {
            aux->priori = nuevaPrioridad;
            encontrado = true;
        }
        aux = aux->sgt;
    }

    if (encontrado) {
        cout << "\n\n\tArea donde se encuentra el libro:  '" << libro << "' cambiada a " << nuevaPrioridad << "\n\n";
        ordenarPrioridad(q);
    } else {
        cout << "\n\n\tElemento no encontrado en la libreria...\n\n";
    }
}

// Función para mostrar el menú principal del inventario
void menuInv() {
	system("color 0f");
	 struct cola q;
    q.del = NULL;
    q.atr = NULL;

    string libro;
    int pr;
    int op;
    
    do {
    cout << "\t\t||         Biblioteca Publica        ||\n";
    cout << "\t\t||___________________________________||\n";
    cout << "\t\t||Menu                               ||\n";
    cout << "\t\t||-----------------------------------||\n";
    cout << "\t\t|| 1. Añadir libro...................||\n";
    cout << "\t\t|| 2. Mostrar libros.................||\n";;
    cout << "\t\t|| 3. Eliminar libro.................||\n";
    cout << "\t\t|| 4. Buscar libro...................||\n";
    cout << "\t\t|| 5. Cambiar stante.................||\n";
    cout << "\t\t|| 6. Atras..........................||\n";
    cout << "\t\t||-----------------------------------||\n";

    cout << "\t\tIngrese una opcion............. ";
        cin >> op;
        switch (op) {
            case 1: {
                cin.ignore();
                // Ingresar elemento a la cola
                cout << "\nIngrese el nombre del libro: ";
                getline(cin, libro);
                cout << "Ingrese el estante o area donde se encontrara: ";
                cin >> pr;
                insertar(q, libro, pr);
                cout << "\n\n\tLibro: " << libro << " Ingresado...\n\n";
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 2: {
                // Mostrar cola
                cout << "\n\nMostrar Inventario\n\n";
                if (q.del != NULL) {
                    mostrarCola(q);
                } else {
                    cout << "\n\nBiblioteca vacia!!!!" << endl;
                }
            	cin.ignore(); // Ignorar el salto de línea pendiente
                cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 3: {
                desencolar(q);
                cout << "\n\n\tLibro eliminado...\n\n";
                cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 4: {
                cin.ignore();
                // Buscar libro
                cout << "\nIngrese el nombre del libro que desea buscar: ";
                getline(cin, libro);
                struct lib* libroEncontrado = buscarLibroBinario(q, libro);
                if (libroEncontrado != NULL) {
                    cout << "\n\n\tLibro encontrado: " << libroEncontrado->libro << " (se encuentra en el stante: " << libroEncontrado->priori << ")\n\n";
                } else {
                    cout << "\n\n\tLibro no encontrado en la biblioteca...\n\n";
                }
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 5: {
                cin.ignore();
                mostrarCola(q);
                // Cambiar prioridad
                cout << "\nIngrese el libro que cambiara de stante: ";
                getline(cin, libro);
                cout << "Ingrese el nuevo stando donde se encontrara: ";
                cin >> pr;
                cambiarPrioridad(q, libro, pr);
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 6:
                // Opción para salir del programa
                break;
        }
        system("cls");
    } while (op != 6);
}

//fin de codigo para cola de prioridad de Inventario principal

//Inicia Area infantil (Árboles)

struct Nodo {
    string libInf; // Cambiado de int a string
    Nodo *izq;
    Nodo *der;
    Nodo *padre;
};

// Funciones principales
void menuInfantil();
Nodo *crearNodo(string, Nodo *);
void insertarNodo(Nodo *&, string, Nodo *);
void mostrarArbol(Nodo *, int);
bool buscarArbol(Nodo *, string);
void eliminar(Nodo *&, string);
Nodo *minimo(Nodo *);
void reemplazar(Nodo *, Nodo *);
void eliminarNodo(Nodo *);
void destruirNodo(Nodo *);

// funciones para ordenamiento de arbol Quicksort
void ordenarAlfabeticamente(Nodo *&);
void obtenerListaLibros(Nodo *, vector<string> &);
void quicksort(vector<string> &, int, int);
Nodo *reconstruirArbol(vector<string> &, int, int, Nodo *);
int particion(vector<string> &, int, int);

Nodo *arbol = NULL;

void menuInfantil() {
	    system("color 0f");
    string libInf;
    int opc, cont;
    do {
        cout << "\n\n\t\t||===================================||" << endl;
        cout << "\t\t||          °AREA INFANTIL°          ||" << endl;
        cout << "\t\t||===================================||" << endl;
        cout << "\t\t||1.-Insertar nuevo libro............||" << endl;
        cout << "\t\t||2.-Mostrar lista de libros.........||" << endl;
        cout << "\t\t||3.-Buscar libro....................||" << endl;
        cout << "\t\t||4.-Eliminar libro del área.........||" << endl;
        cout << "\t\t||5.-Atras...........................||" << endl;
        cout << "\t\t||===================================||" << endl;
        cout << "\n\t\tDigite una opción: ";
        cin >> opc;

        switch (opc) {
            case 1:
                cin.ignore();
                cout << "Digite el nombre del libro: ";
                getline(cin, libInf);
                insertarNodo(arbol, libInf, NULL);
                cout << "\n\n";
                system("pause");
                break;
            case 2:
                cout << "\n\tMostrar lista de libros (orden alfabético):\n\n";
                ordenarAlfabeticamente(arbol);
                mostrarArbol(arbol, cont);
                cout << "\n\n";
                system("pause");
                break;
            case 3:
                cout << "\n\tInsertar libro a buscar:\n\n";
                cin.ignore();
                cout << "Digite el nombre del libro: ";
                getline(cin, libInf);
                if (buscarArbol(arbol, libInf)) {
                    cout << "\n\tLibro: " << libInf << " encontrado";
                } else {
                    cout << "\n\tLibro: " << libInf << " No encontrado";
                }
                cout << "\n\n";
                system("pause");
                break;
            case 4:
    			cout << "\n\tInsertar el nombre del libro a eliminar:\n\n";
    			cin.ignore();  // Limpiar el buffer antes de getline
    			cout << "Digite el nombre del libro: ";
    			getline(cin, libInf);
    			eliminar(arbol, libInf);
    			//cout << "\n\n";
    			cout << "Libro eliminado!!!!!!";
    			cout << "\n\n";
    			system("pause");
    			break;
            case 5:
                break;
        }
        system("cls");
    } while (opc != 5);
}



// Función para crear un nuevo nodo
Nodo *crearNodo(string n, Nodo *padre) {
    Nodo *nuevo_nodo = new Nodo();
    nuevo_nodo->libInf = n;
    nuevo_nodo->izq = NULL;
    nuevo_nodo->der = NULL;
    nuevo_nodo->padre = padre;

    return nuevo_nodo;
}

// Función para insertar un elemento en el árbol
void insertarNodo(Nodo *&arbol, string n, Nodo *padre) {
    if (arbol == NULL) {
        Nodo *nuevo_nodo = crearNodo(n, padre);
        arbol = nuevo_nodo;
    } else {
        string valorRaiz = arbol->libInf;
        if (n < valorRaiz) {
            insertarNodo(arbol->izq, n, arbol);
        } else {
            insertarNodo(arbol->der, n, arbol);
        }
    }
}

// Función para mostrar el árbol
void mostrarArbol(Nodo *arbol, int cont) {
    if (arbol == NULL) {
        return;
    } else {
        mostrarArbol(arbol->izq, cont + 1);

        for (int i = 0; i < cont; i++) {
            cout << "    ";
        }

        cout << arbol->libInf << endl;
        
        mostrarArbol(arbol->der, cont + 1);
    }
}

// Función para buscar un elemento en el árbol
//búsqueda binaria
bool buscarArbol(Nodo *arbol, string n) {
    if (arbol == NULL) {
        return false;
    } else if (arbol->libInf == n) {
        return true;
    } else if (n < arbol->libInf) {
        return buscarArbol(arbol->izq, n);
    } else {
        return buscarArbol(arbol->der, n);
    }
}

// Eliminar
void eliminar(Nodo *&arbol, string n) {
    if (arbol == NULL) {
        return;
    } else if (n < arbol->libInf) {
        eliminar(arbol->izq, n);
    } else if (n > arbol->libInf) {
        eliminar(arbol->der, n);
    } else {
        eliminarNodo(arbol);
    }
}

// Función para determinar el nodo más a la izquierda posible
Nodo *minimo(Nodo *arbol) {
    if (arbol->izq) {
        return minimo(arbol->izq);
    } else {
        return arbol;
    }
}

// Función para reemplazar nodos
void reemplazar(Nodo *arbol, Nodo *nuevoNodo) {
    if (arbol->padre) {
        if (arbol->libInf == arbol->padre->izq->libInf) {
            arbol->padre->izq = nuevoNodo;
        } else if (arbol->libInf == arbol->padre->der->libInf) {
            arbol->padre->der = nuevoNodo;
        }
    }
    if (nuevoNodo) {
        nuevoNodo->padre = arbol->padre;
    }
}

// Función para eliminar un Nodo
void eliminarNodo(Nodo *nodoEliminar) {
    if (nodoEliminar->izq && nodoEliminar->der) {
        Nodo *menor = minimo(nodoEliminar->der);
        nodoEliminar->libInf = menor->libInf;
        eliminarNodo(menor);
    } else if (nodoEliminar->izq) {
        reemplazar(nodoEliminar, nodoEliminar->izq);
        destruirNodo(nodoEliminar);
    } else if (nodoEliminar->der) {
        reemplazar(nodoEliminar, nodoEliminar->der);
        destruirNodo(nodoEliminar);
    } else {
        reemplazar(nodoEliminar, NULL);
        destruirNodo(nodoEliminar);
    }
}

// Función para destruir un Nodo
void destruirNodo(Nodo *nodo) {
    nodo->izq = NULL;
    nodo->der = NULL;
    delete nodo;
}

// Función para ordenar alfabéticamente los libros en el árbol (Quicksort)
void ordenarAlfabeticamente(Nodo *&arbol) {
    if (arbol == NULL) {
        return;
    }

    // Obtener la lista de libros en un arreglo
    vector<string> listaLibros;
    obtenerListaLibros(arbol, listaLibros);

    // Aplicar Quicksort al arreglo
    quicksort(listaLibros, 0, listaLibros.size() - 1);

    // Reconstruir el árbol con la lista ordenada
    arbol = reconstruirArbol(listaLibros, 0, listaLibros.size() - 1, NULL);
}

// Función auxiliar para obtener la lista de libros en el árbol
void obtenerListaLibros(Nodo *arbol, vector<string> &listaLibros) {
    if (arbol == NULL) {
        return;
    }

    obtenerListaLibros(arbol->izq, listaLibros);
    listaLibros.push_back(arbol->libInf);
    obtenerListaLibros(arbol->der, listaLibros);
}

// Función auxiliar para reconstruir el árbol a partir de la lista ordenada
Nodo *reconstruirArbol(vector<string> &listaLibros, int inicio, int fin, Nodo *padre) {
    if (inicio > fin) {
        return NULL;
    }

    int medio = (inicio + fin) / 2;
    Nodo *nuevoNodo = crearNodo(listaLibros[medio], padre);
    nuevoNodo->izq = reconstruirArbol(listaLibros, inicio, medio - 1, nuevoNodo);
    nuevoNodo->der = reconstruirArbol(listaLibros, medio + 1, fin, nuevoNodo);

    return nuevoNodo;
}

// Función auxiliar para intercambiar dos elementos en el arreglo
void intercambiar(vector<string> &listaLibros, int i, int j) {
    string temp = listaLibros[i];
    listaLibros[i] = listaLibros[j];
    listaLibros[j] = temp;
}

// Función principal del algoritmo Quicksort
void quicksort(vector<string> &listaLibros, int inicio, int fin) {
    if (inicio < fin) {
        int indicePivote = particion(listaLibros, inicio, fin);
        quicksort(listaLibros, inicio, indicePivote - 1);
        quicksort(listaLibros, indicePivote + 1, fin);
    }
}

// Función auxiliar para realizar la partición en el algoritmo Quicksort
int particion(vector<string> &listaLibros, int inicio, int fin) {
    string pivote = listaLibros[fin];
    int i = inicio - 1;

    for (int j = inicio; j < fin; j++) {
        if (listaLibros[j] <= pivote) {
            i++;
            intercambiar(listaLibros, i, j);
        }
    }

    intercambiar(listaLibros, i + 1, fin);
    return i + 1;
}

//Fin de Area infantil (Árboles)

//Inicio Libros apilados

struct nodo {
    char libro[100]; 
    struct nodo* sgte;
};

typedef struct nodo* Puntero;

class Pila {
public:
    Pila(void);
    void Apilar(const char[]);
 std::string Desapilar(void); 
    void Cima(void);
    bool PilaVacia(void);
    void MostrarPila(void);
    void DestruirPila(void);

private:
    Puntero cima;
};

Pila::Pila(void) {
    cima = NULL;
}

bool Pila::PilaVacia(void) {
    return (cima == NULL);
}

void Pila::Apilar(const char x[]) {
    Puntero p_aux;
    p_aux = new (struct nodo);
    strcpy(p_aux->libro, x);
    p_aux->sgte = cima;
    cima = p_aux;
}

void Pila::Cima() {
    char x[100];
    if (cima == NULL)
        cout << "\n\n\tPila Vacia...!";
    else {
        strcpy(x, cima->libro);
        cout << "\n\tLa Cima es :" << x << endl;
    }
}

std::string Pila::Desapilar(void) {
    std::string libro;
    Puntero p_aux;

    if (cima == NULL)
        cout << "\n\n\tPila Vacia...!!";
    else {
        p_aux = cima;
        libro = p_aux->libro;
        cima = cima->sgte;
        delete p_aux;
    }
    return libro;
}

void Pila::MostrarPila(void) {
    Puntero p_aux;
    p_aux = cima;

    while (p_aux != NULL) {
        cout << "\t " << p_aux->libro << endl;
        p_aux = p_aux->sgte;
    }
}



void menuApilar(void) {
system("color 0d");
    Pila pila;
    char x[100];
    int op;

    do {
        cout << "\t -------------------------------------------\n";
    cout << "\t|        LIBROS PRESTADOS DEVUELTOS         |\n";
    cout << "\t|-------------------------------------------|\n";
    cout << " \t|                                           |" << endl;
    cout << " \t|  1. INGRESAR LIBRO                        |" << endl;
    cout << " \t|  2. LIBRO ORDENADO (DESAPILADO)           |" << endl;
    cout << " \t|  3. MOSTRAR PILA DE LIBROS                |" << endl;
    cout << " \t|  4. MOSTRAR LIBRO EN LA CIMA              |" << endl;
    cout << " \t|  5. SALIR                                 |" << endl;
    cout << " \t|                                           |" << endl;
    cout << "\t -------------------------------------------\n";
    cout << "\t Ingrese opcion: ";
        cin >> op;

        switch (op) {
            case 1:
                cout << "\n\t INGRESE LIBRO A APILAR: ";
                cin.ignore();  // Limpiar el buffer antes de getline
                cin.getline(x, 100);
                pila.Apilar(x);
                cout << "\n\n\t\tLibro \"" << x << "\" apilado...\n\n";
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;

            case 2:
                if (pila.PilaVacia() == true)
                    cout << "\n\n\tPila de libros Vacia....";
                else {
                    pila.Desapilar();
                    cout << "\n\n\tLibro desapilado\n";
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                }
                break;

            case 3:
                cout << "\n\n\t MOSTRANDO PILA DE LIBROS\n\n";
                if (pila.PilaVacia() != true)
                    pila.MostrarPila();
                else
                    cout << "\n\n\tPila de libros vacia..!!!" << endl;
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            case 4:
                pila.Cima();
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            case 5:
                // Opción para salir del programa
                break;
        }

      //  cout << endl << endl;
        system("cls");

    } while (op != 5);

}

//Fin Libros apilados

//Inicio Administracion de cucursales
// Estructura para representar la dirección de una sucursal
struct Direccion {
    string calle;
    int numero;
    string colonia;
    string estado;
    string pais;
};

// Clase para representar un nodo del grafo
class Sucursal {
public:
    string nombre;
    Direccion direccion;

    Sucursal(string nombre, Direccion direccion) : nombre(nombre), direccion(direccion) {}
};

// Clase para representar el grafo de sucursales
class GrafoSucursales {
private:
    vector<Sucursal> sucursales;

  // Método para agregar una sucursal al grafo
public:
    void agregarSucursal(string nombre, Direccion direccion) {
        Sucursal nuevaSucursal(nombre, direccion);
        sucursales.push_back(nuevaSucursal);
    }

 // Método para buscar una sucursal por nombre
    Sucursal* buscarSucursal(string nombre) {
        for (vector<Sucursal>::iterator it = sucursales.begin(); it != sucursales.end(); ++it) {
            if (it->nombre == nombre) {
                return &(*it);
            }
        }
        return NULL;
    }

 // Método para eliminar una sucursal por nombre
    void eliminarSucursal(string nombre) {
        for (vector<Sucursal>::iterator it = sucursales.begin(); it != sucursales.end(); ++it) {
            if (it->nombre == nombre) {
                sucursales.erase(it);
                break;
            }
        }
    }

// Método para mostrar la lista de sucursales
    void mostrarSucursales() {
        cout << "Lista de Sucursales:" << endl;
        for (vector<Sucursal>::iterator it = sucursales.begin(); it != sucursales.end(); ++it) {
            cout << "- " << it->nombre << " - Dirección: "
                 << it->direccion.calle << " " << it->direccion.numero << ", "
                 << it->direccion.colonia << ", " << it->direccion.estado << ", "
                 << it->direccion.pais << endl;
        }
    }
};

void MenuSucursal() {
		system("color 0f");
	    GrafoSucursales grafo;

    int opcion;
    
    string nombre;

      do {
    cout << "\t\t||===================================||" << endl;
    cout << "\t\t||             Sucursales            ||" << endl;
    cout << "\t\t||___________________________________||" << endl;     	    
    cout << "\t\t||1. Agregar Sucursal................||" << endl;
    cout << "\t\t||2. Buscar Sucursal.................||" << endl;
    cout << "\t\t||3. Eliminar Sucursal...............||" << endl;
    cout << "\t\t||4. Mostrar Sucursales..............||" << endl;
    cout << "\t\t||5. Salir...........................||" << endl;
    cout << "\t\t||===================================||" << endl;
       
        cout << "Ingrese su opción: ";
        cin >> opcion;

        cin.ignore(); // Limpiar el buffer después de leer la opción

        switch (opcion) {
            case 1: {
            	// Agregar Sucursal
                cout << "Ingrese el nombre de la sucursal: ";
                getline(cin, nombre);

                Direccion direccion;
                cout << "Ingrese la dirección de la sucursal:" << endl;
                cout << "Calle: ";
                getline(cin, direccion.calle);
                cout << "Número: ";
                cin >> direccion.numero;
                cin.ignore(); // Limpiar el buffer después de leer el número
                cout << "Colonia: ";
                getline(cin, direccion.colonia);
                cout << "Estado: ";
                getline(cin, direccion.estado);
                cout << "País: ";
                getline(cin, direccion.pais);

                grafo.agregarSucursal(nombre, direccion);
                cout << "Sucursal agregada correctamente." << endl;
                cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 2: {
            	// Buscar Sucursal
                cout << "Ingrese el nombre de la sucursal a buscar: ";
                getline(cin, nombre);

                Sucursal* sucursalBuscada = grafo.buscarSucursal(nombre);
                if (sucursalBuscada != NULL) {
                    cout << "Sucursal encontrada: " << sucursalBuscada->nombre
                         << " - Dirección: " << sucursalBuscada->direccion.calle << " "
                         << sucursalBuscada->direccion.numero << ", " << sucursalBuscada->direccion.colonia
                         << ", " << sucursalBuscada->direccion.estado << ", " << sucursalBuscada->direccion.pais
                         << endl;
                } else {
                    cout << "Sucursal no encontrada" << endl;
                }
            cin.ignore(); // Ignorar el salto de línea pendiente
            cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 3: {
            	// Eliminar Sucursal
                cout << "Ingrese el nombre de la sucursal a eliminar: ";
                getline(cin, nombre);

                grafo.eliminarSucursal(nombre);
                cout << "Sucursal eliminada correctamente." << endl;
                 cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 4: {
            	// Mostrar Sucursales
                grafo.mostrarSucursales();
                 cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
            }
            case 5:
                cout << "Saliendo del programa." << endl;
                 cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
            default:
                cout << "Opción no válida. Intente nuevamente." << endl;
                 cin.ignore(); // Ignorar el salto de línea pendiente
            	cin.get();    // Esperar la entrada del usuario
                break;
        }
    system("cls");
    } while (opcion != 5);
}
//Fin Administracion de sucursales

//codigo principal
int main() {
   system("color 0b");
    setlocale(LC_ALL, "");
    string libInf;
    int opc, cont;
    do {
        cout << "\n\t\t||========================================||" << endl;
        cout << "\t\t||              Menu principal            ||" << endl;
        cout << "\t\t||========================================||" << endl;
        cout << "\t\t||1.-Atencion al cliente..................||" << endl;
        cout << "\t\t||2.-Inventario de libros.................||" << endl;
        cout << "\t\t||3.-Area infantil........................||" << endl;
        cout << "\t\t||4.-Libros por organizar.................||" << endl;
        cout << "\t\t||5.-Administración de sucursales.........||" << endl;
        cout << "\t\t||6.-Salir................................||" << endl;
        cout << "\t\t||========================================||" << endl;
        cout << "\n\t\tDigite una opción: ";
        cin >> opc;
        system("cls"); // Limpia la pantalla
        switch (opc) {
            case 1:
                menuTurno();
                break;
            case 2:
            	menuInv();
                break;
            case 3:
                menuInfantil();
                break;
            case 4:
                menuApilar();
                break;
            case 5:
            	MenuSucursal();
            break;
            case 6:
            	//Salir del programa
            break;
        }
        system("cls");
    } while (opc != 6);

    getch();
    return 0;
}
