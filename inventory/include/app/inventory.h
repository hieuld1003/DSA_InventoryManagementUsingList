#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;




// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();
    List1D<T> &operator=(const List1D<T> &other); 
    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);

    //! thêm hàm này 
    void add(int index ,const T &value);
    void removeAt(int index);
    //
    string toString() const;
    template <typename U> //! thêm vào  để chạy test 
    friend ostream &operator<<(ostream &os, const List1D<T> &list);
};

template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();
    List2D<T> &operator=(const List2D<T> &other);
    int rows() const;
    //! thêm hàm này 
    void removeAt(int index);
    //
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;
    template <typename U> //! thêm vào  để chạy test 
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix);
};
struct InventoryAttribute
{
    string name;
    double value;
    //! thêm
    InventoryAttribute() : name(""), value(0.0) {}  // Constructor mặc định
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
     //! thêm
     // Định nghĩa toán tử so sánh ==
     bool operator==(const InventoryAttribute& other) const {
        return name == other.name && value == other.value;
    }
      // Toán tử in ra ostream
      friend std::ostream &operator<<(std::ostream &os, const InventoryAttribute &attr) {
        return os << attr.toString();
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();
       
    
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
                     
                     
    InventoryManager(const InventoryManager &other);

    int size() const;
       
    
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};
// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>();
    // Sử dụng XArrayList làm danh sách nội bộ
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        pList->add(T());
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++) {
        pList->add(other.get(i));
    }
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    if (pList != nullptr) {
        delete pList;
        pList = nullptr;
    }
}

template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other)
{
    if (this != &other) {
        // Clear the current list
        delete pList;
        pList = new XArrayList<T>();

        // Copy elements from the other list
        for (int i = 0; i < other.size(); i++) {
            pList->add(other.get(i));
        }
    }
    return *this;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    if (index < 0 || index >= pList->size()) {
        throw out_of_range("Index is out of range!");
    }
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    if (index < 0) {
        throw out_of_range("Index is out of range!");
    }
    
    // If index equals size, add to the end of the list
    if (index == pList->size()) {
        pList->add(value);
        return;
    }
    
    // If index is within the current range, replace the element
    if (index < pList->size()) {
        pList->removeAt(index);
        pList->add(index, value);
    } else {
        // Index > size
        throw out_of_range("Index is out of range!");
    }
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < pList->size(); i++) {
        ss << pList->get(i);
        if (i < pList->size() - 1) {
            ss << ", ";
        }
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    os << list.toString();
    return os;
}

////****////
template <typename T>
void List1D<T>::add(int index,const T &value)
{
    // TODO
    if (index < 0 || index > pList->size()) {
        throw out_of_range("Index is out of range!");
    }
    pList->add(index, value);
}

template<typename T>
void List1D<T>::removeAt(int index) {
    // TODO
    if (index < 0 || index >= pList->size()) {
        throw out_of_range("Index is out of range!");
    }
    pList->removeAt(index);
}
////****////

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T>*>();
}

template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other)
{
    if (this != &other) {
        // Clear the current matrix
        for (int i = 0; i < pMatrix->size(); i++) {
            IList<T>* row = pMatrix->get(i);
            if (row != nullptr) {
                delete row;
            }
        }
        delete pMatrix;
        pMatrix = new XArrayList<IList<T>*>();

        // Copy rows from the other matrix
        for (int i = 0; i < other.rows(); i++) {
            List1D<T> currentRow = other.getRow(i);
            IList<T>* newRow = new XArrayList<T>();
            for (int j = 0; j < currentRow.size(); j++) {
                newRow->add(currentRow.get(j));
            }
            pMatrix->add(newRow);
        }
    }
    return *this;
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    pMatrix = new XArrayList<IList<T>*>();
    
    for (int i = 0; i < num_rows; i++) {
        // Create a new list for each row
        IList<T>* newRow = new XArrayList<T>();
        
        // Copy elements from the array[i] to the new row
        for (int j = 0; j < array[i].size(); j++) {
            newRow->add(array[i].get(j));
        }
        
        // Add the row to the matrix
        pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList<IList<T>*>();
    
    // Copy each row from the other matrix
    for (int i = 0; i < other.rows(); i++) {
        // Get the current row from other
        List1D<T> currentRow = other.getRow(i);
        
        // Create a new row for this matrix
        IList<T>* newRow = new XArrayList<T>();
        
        // Copy each element from the current row
        for (int j = 0; j < currentRow.size(); j++) {
            newRow->add(currentRow.get(j));
        }
        
        // Add the new row to this matrix
        pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    if (pMatrix != nullptr) {
        // Delete each row
        for (int i = 0; i < pMatrix->size(); i++) {
            IList<T>* row = pMatrix->get(i);
            if (row != nullptr) {
                delete row;
            }
        }
        
        // Delete the matrix itself
        delete pMatrix;
        pMatrix = nullptr;
    }
}

template <typename T>
int List2D<T>::rows() const
{
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    if (rowIndex < 0 || rowIndex > pMatrix->size()) {
        throw out_of_range("Index is out of range!");
    }
    
    // Create a new row
    IList<T>* newRow = new XArrayList<T>();
    
    // Copy elements from the input row
    for (int i = 0; i < row.size(); i++) {
        newRow->add(row.get(i));
    }
    
    // If rowIndex equals size, add to the end of the matrix
    if (rowIndex == pMatrix->size()) {
        pMatrix->add(newRow);
        return;
    }
    
    // Otherwise, replace the existing row at the specified index
    // First, delete the old row to prevent memory leaks
    IList<T>* oldRow = pMatrix->get(rowIndex);
    if (oldRow != nullptr) {
        delete oldRow;
    }
    
    // Then, replace it with the new row
    pMatrix->removeAt(rowIndex);
    pMatrix->add(rowIndex, newRow);
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
        throw out_of_range("Index is out of range!");
    }
    
    IList<T>* row = pMatrix->get(rowIndex);
    if (colIndex < 0 || colIndex >= row->size()) {
        throw out_of_range("Index is out of range!");
    }
    
    return row->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
        throw out_of_range("Index is out of range!");
    }
    
    List1D<T> result;
    IList<T>* row = pMatrix->get(rowIndex);
    
    for (int i = 0; i < row->size(); i++) {
        result.add(row->get(i));
    }
    
    return result;
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    
    for (int i = 0; i < pMatrix->size(); i++) {
        IList<T>* row = pMatrix->get(i);
        
        ss << "[";
        for (int j = 0; j < row->size(); j++) {
            ss << row->get(j);
            if (j < row->size() - 1) {
                ss << ", ";
            }
        }
        ss << "]";
        
        if (i < pMatrix->size() - 1) {
            ss << ", ";
        }
    }
    
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

////****////
template <typename T>
void List2D<T>::removeAt(int index){
    if (index < 0 || index >= pMatrix->size()) {
        throw out_of_range("Index is out of range!");
    }
    IList<T>* row = pMatrix->get(index);
    if (row != nullptr) {
        delete row;
    }
    pMatrix->removeAt(index);
}



#endif /* INVENTORY_MANAGER_H */
