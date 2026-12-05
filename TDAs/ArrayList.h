// Vamos a crear el TDA ArrayList (Vector en c++)

/*
Constuctor: Se construye el objeto normalmente
Constructor Copia: Se llama cuando se crea un nuevo objeto y es igual a uno ya creado
Operador Asignación (=): Se llama cuando ambos objetos están creados y necesito que sean iguales
Destructor: Se llama automáticamente cuando termina el programa y libera memoria
*/


// Esto de aquí sirve para que esto solo se llame una única vez y evitar duplicados
#pragma once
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
};