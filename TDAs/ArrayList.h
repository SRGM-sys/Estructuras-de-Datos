// Vamos a crear el TDA ArrayList (Vector en c++)

/* COSAS IMPORTANTES
Constuctor: Se construye el objeto normalmente
Constructor Copia: Se llama cuando se crea un nuevo objeto y es igual a uno ya creado
Operador Asignación (=): Se llama cuando ambos objetos están creados y necesito que sean iguales
Destructor: Se llama automáticamente cuando termina el programa y libera memoria
Función amiga: Permite crear reglas de como la clase se comporta ante "<<", ">>", "+", "!=", etc;
*/

//-------------------------------------------------------------------------------

/* OPERADORES BINARIOS EN C++
Todo operador binario tiene dos lados: IZQUIERDA (operador) DERECHA.

1. Cuando tenemos el formato ESTA_CLASE (operador) OTRA_CLASE
   Ejemplos: lista1 = lista2; | lista1 != lista2; | miVector + 5;
   Aquí no hace falta 'friend' porque el objeto de la izquierda es 'this' (tu propia clase),
   y tú tienes control total sobre su código.

2. Cuando tenemos el formato OTRA_CLASE (operador) ESTA_CLASE
   Ejemplos: cout << lista; | cin >> lista; | 5 + miVector;
   Como no podemos modificar el código de clases externas (como std::ostream o tipos primitivos
   como int) para agregarles métodos, creamos una función fuera de la clase. Le ponemos 'friend'
   para darle permiso de acceder a los atributos/métodos privados de ESTA_CLASE si los necesita.
*/


// Guardas de inclusión de cabeceras
#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <iostream>
#include <string>
#include <sstream>    // Construir toString() con datos genéricos
#include <stdexcept>  // Para lanzar las excepciones: out_of_range e invalid_argument

// En C++ los datos primitivos también pueden ser genéricos.
// Al compilar C++ hace su propio Wrapped :D
template <typename E>
class ArrayList{

private:
	E* elements;
	int count; 		// Tamaño
	int capacity;   // Capacidad XD
	
	void copiarDesde(const ArrayList<E>& other){
		capacity = other.capacity;
		count = other.count;
		elements = new E[capacity];
		for(int i = 0; i < count; i++){
			elements[i] = other.elements[i];
		}
	}
	
	void addCapacity(){
		if(count == capacity){
			capacity *= 2;
			E* newElements = new E[capacity];
			for(int i = 0; i < count; i++){
				newElements[i] = elements[i];
			}
			delete[] elements;
			elements = newElements;
		}
	}
	
	void checkIndex(int index) const{
		if(index < 0 || index >= count){
			throw std::out_of_range("Indice fuera de rango: " + std::to_string(index));
		}
	}
	
public:
	
	// ======================== CICLO DE VIDA ================================
	
	// Constructor por defecto
	ArrayList(int initialCapacity = 10){
		capacity = initialCapacity;
		count = 0;
		elements = new E[capacity];
	}
	
	// Constructor de copia
	ArrayList(const ArrayList<E>& other){
		copiarDesde(other);
	}
	
	// Operador de asignación (=)
	ArrayList<E>& operator=(const ArrayList<E>& other){
		// Si ambas listas son diferentes
		if(this != &other){
			delete[] elements;
			copiarDesde(other);
		}
		
		return *this;
	}
	
	// Destructor
	~ArrayList(){
		delete[] elements;
	}
	

	// ========================== IMPLEMENTACIÓN ARRAYLIST ===================
	void addFirst(const E& e){
		addCapacity();
		for(int i = count; i > 0; i--){
			elements[i] = elements[i-1];
		}
		elements[0] = e;
		count++;
	}
	
	void addLast(const E& e){
		addCapacity();
		elements[count] = e;
		count++;
	}
	
	E removeFirst(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacía");
		
		return remove(0);
	}
	
	E removeLast(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacía");
		return remove(count-1);		
	}
	
	// Const: Le prometemos al compilador que este método no modificará los atributos de clase
	int size() const{
		return count;
	}
	
	bool isEmpty() const{
		return count == 0;
	}
	
	// Con esto de aquí prohibimos el acceso a los datos que ya tenía la lista
	void clear(){
		count = 0;
	}
	
	bool add(int index, const E& element){
		if(index > count || index < 0) return false;
		
		addCapacity();
		for(int i = count; i > index; i--){
			elements[i] = elements[i-1];
		}
		elements[index] = element;
		count++;
		return true;
	}
	
	E remove(int index){
		checkIndex(index);
		E removedElement = elements[index];
		
		for(int i = index; i < count - 1; i++){
			elements[i] = elements[i+1];
		}
		count--;
		return removedElement;
	}
	
	E get(int index) const{
		checkIndex(index);
		return elements[index];
	}
	
	E set(int index, const E& element){
		checkIndex(index);
		E oldElement = elements[index];
		elements[index] = element;
		return oldElement;
	}
	
	
	// ============================== UTILIDADES ==================================
	
	std::string toString() const{
		std::ostringstream oss;
		oss << "[";
		for(int i = 0; i < count; i++){
			oss << elements[i];
			// Si no es el último elemento
			if(i < count-1){
				oss << ", ";
			}
		}
		oss << "]";
		return oss.str();
	}
	
	// Función amiga para cout<<lista
	friend std::ostream& operator<<(std::ostream& os, const ArrayList<E>& list){
		os << list.toString();
		return os;
	}
	
};

#endif