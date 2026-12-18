// TDA LinkedList (Circular Doblemente Enlazada)

// Guardas de inclusión de cabecera
#ifndef CDLINKEDLIST_H
#define CDLINKEDLIST_H

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>

// Definimos clase genérica
template <typename E>
class CDLinkedList{

private:
	
	struct Node{
		E data;
		Node* next;
		Node* previous;
		
		Node(const E& element){
			data  = element;
			next = nullptr;
			previous = nullptr;
		}
	};
	
	Node* head;
	Node* tail;
	int count;   // Tamaño
	
	// Complemento de constructor de copia
	void copiarDesde(const CDLinkedList<E>& other){
		head = nullptr;
		tail = nullptr;
		count = 0;
		
		Node* current = other.head;
		for(int i = 0; i < other.count; i++){
			addLast(current->data);
			current = current->next;
		}
	}
	
	// Devuelve el Nodo del índice exacto
	// Optimizado para Doblemente Enlazada
	Node* getNode(int index) const{
		// Si está en la primera mitad empiezo desde la cabeza
		Node* current;
		if(index < count/2){
			current = head;
			for(int i = 0; i < index; i++){
				current = current->next;
			}
		}
		// Caso contrario desde la cola
		else{
			current = tail;
			for(int i = count-1; i > index; i--){
				current = current->previous;
			}
		}
		
		return current;
	}
	
	void checkIndex(int i ) const{
		if(i < 0 || i >= count){
			throw std::out_of_range("Indice fuera de rango");
		}
	}
	
	// Si añadimos elementos a una lista vacía
	void configurarVacio(Node* newNode){
		head = newNode;
		tail = newNode;
		
		tail->next = head;
		head->previous = tail;
	}
	
	void anularExtremos(){
		head = nullptr;
		tail = nullptr;
	}
	
	// Obtenemos el elemento del nodo y eliminamos el contenedor
	E removerElemento(Node* removedNode){
		E removedElement = removedNode->data;
		delete removedNode;
		count--;
		return removedElement;
	}
	
public:
	
	// Constructor por defecto
	CDLinkedList(){
		head = nullptr;
		tail = nullptr;
		count = 0;
	}
	
	// Constructor de copia	
	CDLinkedList(const CDLinkedList<E>& other){
		copiarDesde(other);
	}
	
	// Operador de asignación (=)
	CDLinkedList<E>& operator=(const CDLinkedList<E>& other){
		// Si ambas son diferentes
		if(this != &other){
			clear();
			copiarDesde(other);
		}
		
		return *this;
	}
	
	// Destructor
	~CDLinkedList(){
		clear();
	}
	
	
	// ========================== IMPLEMENTACIÓN CDLINKEDLIST ===================

	void addFirst(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			newNode->next = head;
			newNode->previous = tail;
			head->previous = newNode;
			tail->next = newNode;
			
			head = newNode;
		}
		
		count++;
	}
	
	void addLast(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			tail->next = newNode;
			newNode->next = head;
			newNode->previous = tail;
			head->previous = newNode;
			
			tail = newNode;
		}
		
		count++;
	}
	
	E removeFirst(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = head;
		
		if(count == 1) anularExtremos();
		else{
			head = head->next;
			tail->next = head;
			head->previous = tail;
		}
		
		return removerElemento(removedNode);
	}
	
	E removeLast(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = tail;
		
		if(count == 1) anularExtremos();
		else{
			Node* previoTail = tail->previous;
			previoTail->next = head;
			head->previous = previoTail;
			
			tail = previoTail;
		}
		
		return removerElemento(removedNode);
	}
	
	int size() const{
		return count;
	}
	
	bool isEmpty() const{
		return count == 0;
	}
	
	void clear(){
		for(int i = 0; i < count; i++){
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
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
			
			count++;
		}
		
		return true;
	}
	
	E remove(int i){
		checkIndex(i);
		
		if(i == 0) return removeFirst();
		if(i == count-1) return removeLast();
		
		// Obtenemos el nodo a remover y sus adyacientes
		Node* previousNode = getNode(i-1);
		Node* removedNode = previousNode->next;
		Node* nextNode = removedNode-> next;
		
		// Actualizamos conexiones
		previousNode->next = nextNode;
		nextNode->previous = previousNode;
		
		// Eliminamos el nodo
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
		for(int i = 0; i < count; i++){
			oss << current->data;
			// Si no es el último elemento
			if(i < count-1){
				oss << ", ";
			}
			current = current->next;
		}
		oss << "]";
		return oss.str();
	}
	
	// Función amiga para presentar lista de listas
	friend std::ostream& operator<<(std::ostream& os, const CDLinkedList<E>& list){
		os << list.toString();
		return os;
	}
	
};

#endif