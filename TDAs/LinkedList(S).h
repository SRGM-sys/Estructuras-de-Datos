// TDA linkedList (Simplemente Enlazada)

/* -- NUEVO OPERADOR --
Operador Arrow (->): Sirve para acceder a los métodos o atributos de un puntero
*/

// Guardas de inclusión de cabecera
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <string>
#include <sstream>   // Para construir toString()
#include <stdexcept>

// Definimos esta clase como genérica
template <typename E>
class LinkedList{
	
private:
	
	struct Node{
		E data;
		Node* next;
		
		Node(const E& element) : data(element), next(nullptr) {}

	};
	
	Node* head; 
	Node* tail;
	int count;  // Tamaño
	
	void copiarDesde(const LinkedList<E>& other){
		head = nullptr;
		tail = nullptr;
		count = 0;
		
		// Básicamente es un constructor que copia todos los valores de un LinkedList ya creado
		Node* current = other.head;
		while(current != nullptr){
			addLast(current->data);
			current = current->next;
		}
	}
	
	// Devuelve el Nodo de ese índice exacto
	Node* getNode(int index) const{
		Node* current = head;
		for(int i= 0; i < index; i++){
			current = current->next;
		}
		
		return current;
	}
	
	void checkIndex(int i) const{
		if(i < 0 || i >=count){
			throw std::out_of_range("Indice fuera de rango: "+std::to_string(i));
		}
	}
	
	// Esto es si añadimos elementos a una lista vacía
	void configurarVacio(Node* newNode){
		head = newNode;
		tail = newNode;
	}
	
	
public:
	
	// Constructor por defecto
	LinkedList(){
		head = nullptr;
		tail = nullptr;
		count = 0;
	}
	
	// Constructor de copia
	LinkedList(const LinkedList<E>& other){
		copiarDesde(other);
	}
	
	// Operador de asignación (=)
	LinkedList<E>& operator=(const LinkedList<E>& other){
		// Si ambas listas son diferentes
		if(this != &other){
			clear();
			copiarDesde(other);
		}
		
		return *this;
	}
	
	// Destructor
	~LinkedList(){
		clear();
	}
	
	
	// ========================== IMPLEMENTACIÓN LINKEDLIST ===================
	
	void addFirst(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			newNode->next = head;
			head = newNode;
		}
		
		count++;
	}
	
	void addLast(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			tail->next = newNode;
			tail = newNode;
		}
		
		count++;
	}
	
	E removeFirst(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		return remove(0);
	}
	
	E removeLast(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		return remove(count-1);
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
			Node* previous = getNode(i - 1);
			Node* newNode = new Node(element);
			newNode->next = previous->next;
			previous->next = newNode;
			count++;
		}
		
		return true;
	}
	
	E remove(int i){
		checkIndex(i);
		Node* removedNode;
		
		if(i == 0){
			removedNode = head;
			head = head->next;
			
			// Si la lista quedó vacía
			if(head == nullptr){
				tail = nullptr;
			}
		}else{
			// 1) Obtengo el anterior a eliminar
			// 2) Asigno el nodo a remover en base al anterior
			// 3) El nodo anterior apunta al siguiente del nodo a remover
			Node* previous = getNode(i - 1);
			removedNode = previous->next;
			previous->next = removedNode->next;
			
			// Si el nodo removido es el último, el anterior pasa a ser tail
			if(removedNode == tail){
				tail = previous;
			}
		}
		
		E removedElement = removedNode->data;
		delete removedNode;
		count--;
		return removedElement;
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
	
	friend std::ostream& operator<<(std::ostream& os, const LinkedList<E>& list){
		os << list.toString();
		return os;
	}
	
	// ========================== ITERADOR ====================================
	class Iterator{
		private:
			Node* current;
			
		public:
			Iterator(Node* node){
				current = node;
			}
			
			E& operator*() const{
				return current->data;
			}
			
			Iterator& operator++(){
				if(current != nullptr){
					current = current->next;
				}
				return *this;
			}
			
			Iterator operator++(int){
				Iterator temp = *this;
				++(*this);
				return temp;
			}
			
			bool operator==(const Iterator& other) const{
				return current == other.current;
			}
			
			bool operator!=(const Iterator& other) const{
				return current != other.current;
			}
	};
	
	Iterator begin() const{
		return Iterator(head);
	}	
	
	Iterator end() const{
		return Iterator(nullptr);
	}
};

#endif