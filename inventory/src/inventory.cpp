
#include "app/inventory.h"
// // -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    attributesMatrix = List2D<InventoryAttribute>();
    productNames = List1D<string>();
    quantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    // Return the attributes for the specified product
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    // Return the name for the specified product
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    // Return the quantity for the specified product
    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    // Update the quantity for the specified product
    quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    attributesMatrix.removeAt(index);
    productNames.removeAt(index);
    quantities.removeAt(index);
}


//! tăng dần của cái gì
List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    List1D<int> matchingIndices;
    List1D<double> matchingValues;
    List1D<int> matchingQuantities;
    
    // Find matching products that meet the criteria
    for (int i = 0; i < size(); i++) {
        List1D<InventoryAttribute> attrs = getProductAttributes(i);
        
        // Find attribute by name
        bool attributeFound = false;
        double attrValue = 0.0;
        
        for (int j = 0; j < attrs.size(); j++) {
            if (attrs.get(j).name == attributeName) {
                attributeFound = true;
                attrValue = attrs.get(j).value;
                break;
            }
        }
        
        if (!attributeFound) {
            continue;
        }
        
        int quantity = getProductQuantity(i);
        
        if (attrValue >= minValue && attrValue <= maxValue && quantity >= minQuantity) {
            matchingIndices.add(i);
            matchingValues.add(attrValue);
            matchingQuantities.add(quantity);
        }
    }
    
    // Sort using insertion sort
    for (int i = 1; i < matchingIndices.size(); i++) {
        double keyValue = matchingValues.get(i);
        int keyIndex = matchingIndices.get(i);
        int keyQuantity = matchingQuantities.get(i);
        int j = i - 1;
        
        while (j >= 0) {
            double currentValue = matchingValues.get(j);
            int currentQuantity = matchingQuantities.get(j);
            int currentIndex = matchingIndices.get(j);
            
            // Primary sort by attribute value (ascending or descending)
            bool shouldSwap = false;
            
            if (currentValue != keyValue) {
                // If values are different, sort by value (ascending or descending)
                shouldSwap = (ascending && currentValue > keyValue) || 
                            (!ascending && currentValue < keyValue);
            } 
            else {
                // If values are equal, sort by quantity (in SAME direction as primary sort)
                if (currentQuantity != keyQuantity) {
                    shouldSwap = ascending ? 
                                (currentQuantity > keyQuantity) : 
                                (currentQuantity < keyQuantity);
                }
                // If quantities are also equal, preserve original order
                else {
                    shouldSwap = ascending ? (currentIndex > keyIndex) : (currentIndex < keyIndex);
                }
            }
            
            if (shouldSwap) {
                matchingValues.set(j + 1, currentValue);
                matchingIndices.set(j + 1, currentIndex);
                matchingQuantities.set(j + 1, currentQuantity);
                j--;
            } else {
                break;
            }
        }
        
        matchingValues.set(j + 1, keyValue);
        matchingIndices.set(j + 1, keyIndex);
        matchingQuantities.set(j + 1, keyQuantity);
    }
    
    // Build result list of product names in the sorted order
    List1D<string> result;
    for (int i = 0; i < matchingIndices.size(); i++) {
        result.add(getProductName(matchingIndices.get(i)));
    }
    
    return result;
}


void InventoryManager::removeDuplicates()
{
    // TODO
    // Create new collections for the unique products
    // So sánh từng cặp sản phẩm (tên + thuộc tính)
    // Nếu trùng: cộng số lượng, xóa sản phẩm sau
    for (int i = 0; i < size(); i++) {
        string namei = getProductName(i);
        List1D<InventoryAttribute> attrsi = getProductAttributes(i);
        
        // So sánh với các sản phẩm phía sau
        for (int j = i + 1; j < size(); j++) {
            string namej = getProductName(j);
            List1D<InventoryAttribute> attrsj = getProductAttributes(j);
            
            // Kiểm tra tên sản phẩm
            if (namei == namej) {
                // Kiểm tra các thuộc tính
                bool sameAttributes = true;
                if (attrsi.size() != attrsj.size()) {
                    sameAttributes = false;
                } else {
                    for (int k = 0; k < attrsi.size(); k++) {
                        if (!(attrsi.get(k) == attrsj.get(k))) {
                            sameAttributes = false;
                            break;
                        }
                    }
                }
                
                // Nếu trùng tên và thuộc tính
                if (sameAttributes) {
                    // Cộng số lượng
                    int newQuantity = getProductQuantity(i) + getProductQuantity(j);
                    updateQuantity(i, newQuantity);
                    
                    // Xóa sản phẩm thứ j
                    removeProduct(j);
                    
                    // Giảm j để kiểm tra lại vị trí mới sau khi xóa
                    j--;
                }
            }
        }
    }
}

//! Hàm này có gọi removeDuplicates hay không
InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2)
{
    // TODO
    InventoryManager result;
    
    // Thêm hết sản phẩm từ inv1
    for (int i = 0; i < inv1.size(); i++) {
        result.addProduct(
            inv1.getProductAttributes(i),
            inv1.getProductName(i),
            inv1.getProductQuantity(i)
        );
    }
    
    // Thêm hết sản phẩm từ inv2
    for (int i = 0; i < inv2.size(); i++) {
        result.addProduct(
            inv2.getProductAttributes(i),
            inv2.getProductName(i),
            inv2.getProductQuantity(i)
        );
    }
    
    // Không cần gọi removeDuplicates() vì đề bài không yêu cầu
    
    return result;
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2,
                             double ratio) const
{
    // TODO
    int totalSize = size();
    double exactSize = totalSize * ratio;
    int intPart = static_cast<int>(exactSize); // Get integer part
    double fracPart = exactSize - intPart;    // Get fractional part
    
    const double epsilon = 1e-6;
    
    // Round UP if there's any significant fractional part
    int section1Size = (fracPart > epsilon) ? (intPart + 1) : intPart;
    if (section1Size < 0) section1Size = 0;
    if (section1Size > totalSize) section1Size = totalSize;
    
    // Xóa dữ liệu hiện tại của section1 và section2
    section1 = InventoryManager();
    section2 = InventoryManager();
    
    // Copy sản phẩm đầu đến cắt vào section1
    for (int i = 0; i < section1Size; i++) {
        section1.addProduct(
            getProductAttributes(i),
            getProductName(i),
            getProductQuantity(i)
        );
    }
    
    // Copy phần còn lại vào section2
    for (int i = section1Size; i < totalSize; i++) {
        section2.addProduct(
            getProductAttributes(i),
            getProductName(i),
            getProductQuantity(i)
        );
    }
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return productNames;
}

List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return quantities;
}

string InventoryManager::toString() const
{
    // TODO
    stringstream ss;
    ss << "InventoryManager[" << endl;
    
    // Format AttributesMatrix
    ss << "  AttributesMatrix: [";
    for (int i = 0; i < size(); i++) {
        ss << "[";
        List1D<InventoryAttribute> attrs = getProductAttributes(i);
        for (int j = 0; j < attrs.size(); j++) {
            ss << attrs.get(j).name << ": " << fixed << setprecision(6) << attrs.get(j).value;
            if (j < attrs.size() - 1) {
                ss << ", ";
            }
        }
        ss << "]";
        if (i < size() - 1) {
            ss << ", ";
        }
    }
    ss << "]," << endl;
    
    // Format ProductNames
    ss << "  ProductNames: [";
    for (int i = 0; i < size(); i++) {
        ss << getProductName(i);
        if (i < size() - 1) {
            ss << ", ";
        }
    }
    ss << "]," << endl;
    
    // Format Quantities
    ss << "  Quantities: [";
    for (int i = 0; i < size(); i++) {
        ss << getProductQuantity(i);
        if (i < size() - 1) {
            ss << ", ";
        }
    }
    ss << "]" << endl;
    
    ss << "]";
    return ss.str();
}