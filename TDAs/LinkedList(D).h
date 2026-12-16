// TDA DoublyLinkedList (Doblemente Enlazada)

// Guardas de inclusión de cabecera
#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
#include <string>
#include <sstream> // Para el toString()
#include <stdexcept>

// Clase genérica
template <typename E>
class DoublyLinkedList{

private:
	
	struct Node{
		E data;
		Node* next;
		Node* previous;
		
		Node(const E& element){
			data = element;
			next = nullptr;
			previous = nullptr;
		}
	};
	
	Node* head;
	Node* tail;
	int count; // Tamaño
	
	void copiarDesde(const DoublyLinkedList<E>& other){
		head = nullptr;
		tail = nullptr;
		count = 0;
		
		// Constructor que copia todos los valores de una lista ya creada
		Node* current = other.head;
		while(current != nullptr){
			addLast(current->data);
			current = current->next;
		}
	}
	
	// Devuelve el nodo de ese índice exacto
	// Este esta optimizado, dependiendo a que mitad pertenece el índice
	Node* getNode(int index) const{
		Node* current;
		
		if(index < count / 2){
			current = head;
			for(int i = 0; i < index; i++){
				current = current->next;
			}
		}
		
		else{
			current = tail;
			for(int i = count-1; i > index; i--){
				current = current->previous;
			}
		}
		
		return current;
	}
	
	// Validamos el índice
	void checkIndex(int index) const{
		if(index < 0 || index >= count){
			throw std::out_of_range("Indice fuera de rango");
		}
	}
	
	// Esto es si añadimos elementos a una lista vacía
	void configurarVacio(Node* newNode){
		head = newNode;
		tail = newNode;
	}
	
	// Este método de aquí es para evitar repetir código al remover nodos
	E removerElemento(Node* removedNode){
		E removedElement = removedNode->data;
		delete removedNode;
		count--;
		return removedElement;
	}
	
public:

	// Constructor por defecto
	DoublyLinkedList(){
		head = nullptr;
		tail = nullptr;
		count = 0;
	}	
	
	// Constructor de copia
	DoublyLinkedList(const DoublyLinkedList<E>& other){
		copiarDesde(other);
	}
	
	// Operador de asignación (=)
	DoublyLinkedList<E>& operator=(const DoublyLinkedList<E>& other){
		
		// Si son diferentes
		if(this != &other){
			clear();
			copiarDesde(other);
		}
		
		return *this;
	}
	
	// Destructor
	~DoublyLinkedList(){
		clear();
	}
	
	// ========================== IMPLEMENTACIÓN DOUBLYLINKEDLIST ===================

	void addFirst(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			newNode->next = head;
			head->previous = newNode;
			head = newNode;
		}
		
		count ++;
	}
	
	void addLast(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			tail->next = newNode;
			newNode->previous = tail;
			tail = newNode;
		}
		count++;
	}
	
	E removeFirst(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = head;
		head = head->next;
		
		if(head == nullptr) tail = nullptr;
		else head->previous = nullptr;
		
		return removerElemento(removedNode);
	}
	
	E removeLast(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = tail;
		tail = tail->previous;
		
		if(tail == nullptr) head = nullptr;
		else tail->next = nullptr;
		
		return removerElemento(removedNode);
	}
	
	int size() const{
		return count;
	}
	
	bool isEmpty() const{
		return count == 0;
	}
	
	void clear(){
		while(head != nullptr){
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		tail = nullptr;
		count = 0;
	}

	bool add(int i, const E& element){
		if(i > count || i < 0) return false;
		
		if(i == 0) addFirst(element);
		else if(i == count) addLast(element);
		
		else{
			Node* newNode = new Node(element);
			Node* previousNode = getNode(i-1);
			Node* nextNode = previousNode->next;
			
			newNode->previous = previousNode;
			newNode->next = nextNode;
			
			previousNode->next = newNode;
			nextNode->previous = newNode;
			
			count ++;
		}
		
		return true;
	}
	
	E remove(int i){
		checkIndex(i);
		
		if(i == 0) return removeFirst();
		if(i == count-1) return removeLast();
		
		// 1) Obtener el nodo a remover, su anterior y posterior
		Node* removedNode = getNode(i);
		Node* nextNode = removedNode->next;
		Node* previousNode = removedNode->previous;
		
		// 2) Actualizar conexiones
		previousNode->next = nextNode;
		nextNode->previous = previousNode;
		
		// 3) Eliminar el nodo removido
		return removerElemento(removedNode);		
	}
	
	E get(int i) const{
		checkIndex(i);
		return getNode(i)->data;
	}
	
	E set(int i, const E& element){
		checkIndex(i);
		Node* node = getNode(i);
		E oldElement = node->data;
		node->data = element;
		return oldElement;
	}
	
	std::string toString() const{
		std::ostringstream oss;
		oss << "[";
		Node* current = head;
		while(current != nullptr){
			oss << current->data;
			// Si no es el último elemento
			if(current->next != nullptr){
				oss << ", ";
			}
			current = current->next;
		}
		oss << "]";
		return oss.str();
	}
	
	// Función amiga para presentar lista de listas
	friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<E>& list){
		os << list.toString();
		return os;
	}
};
#endif