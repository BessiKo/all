template <class T> Array<T>::Array(int size) : head(nullptr), len(0) {
    if (size > 0) {
        head = new T[size];
        len = size;
    }
}

// Конструктор из JSON объекта
template <class T> Array<T>::Array(const string& name, const json& input) : head(nullptr), len(0) {
    // Проверяем наличие массива с заданным именем в JSON структуре
    if (input.contains("arrays") && input["arrays"].contains(name)) {
        // Получаем длину массива из JSON
        len = input["arrays"][name]["length"];
        if (len > 0) {
            // Выделяем память под массив
            head = new T[len];
            int i = 0;
            // Копируем элементы из JSON в массив
            for (auto& entry : input["arrays"][name]["elements"]) {
                head[i++] = entry; // Присваивание элемента массива из JSON
            }
        }
    }
}

template <class T> Array<T>::~Array() {
    if (head != nullptr) {
        delete[] head;
    }
}

template <class T> int Array<T>::getLength() const { return len; }

template <class T> bool Array<T>::isHeadNull() const { return head == nullptr; }

template <class T> void Array<T>::addToEnd(const T& element) {
    T* newNode = new T[len + 1];
    for (int i = 0; i < len; i++) {
        newNode[i] = head[i];
    }
    newNode[len] = element;
    if (head != nullptr) {
        delete[] head;
    }
    head = newNode;
    len++;
}

template <class T> T Array<T>::getIndex(int index) const {
    if (index < 0 || index >= len) {
        throw out_of_range("Неверный индекс");
    }
    return head[index];
}

template <class T> void Array<T>::replaceIndex(const T& element, int index) {
    if (index < 0 || index >= len) {
        throw out_of_range("Неверный индекс");
    }
    head[index] = element;
}

template <class T> void Array<T>::addIndex(const T& element, int index) {
    if (index < 0 || index > len) {
        throw out_of_range("Неверный индекс");
    }
    T* newArray = new T[len + 1];

    int i = 0;
    for (; i < index; i++) {
        newArray[i] = head[i];
    }

    newArray[index] = element;

    for (; i < len; i++) {
        newArray[i + 1] = head[i];
    }

    if (head != nullptr) {
        delete[] head;
    }
    head = newArray;
    len++;
}

template <class T> void Array<T>::deleteIndex(int index) {
    if (index < 0 || index >= len) {
        throw out_of_range("Неверный индекс");
    }
    if (len == 0) {
        throw logic_error("Нельзя удалить из пустого массива");
    }

    if (len == 1) {
        delete[] head;
        head = nullptr;
        len = 0;
        return;
    }

    T* newArray = new T[len - 1];

    for (int i = 0; i < index; i++) {
        newArray[i] = head[i];
    }

    for (int i = index; i < len - 1; i++) {
        newArray[i] = head[i + 1];
    }

    delete[] head;
    head = newArray;
    len--;
}

template <class T> void Array<T>::print() const {
    if (len == 0) {
        cout << "Массив пуст" << endl;
        return;
    }

    for (int i = 0; i < len; i++) {
        cout << i + 1 << ") " << head[i] << endl;
    }
    cout << endl;
}

// Преобразование массива в JSON объект
template <class T> void Array<T>::arrayToJSON(const string& name, json& output) {
    // Сохраняем длину массива
    output["arrays"][name]["length"] = len;

    // Создаем JSON массив для элементов
    output["arrays"][name]["elements"] = json::array();

    // Добавляем все элементы в JSON массив
    for (int i = 0; i < len; i++) {
        output["arrays"][name]["elements"] += head[i]; // Добавление элемента в JSON массив
    }
}