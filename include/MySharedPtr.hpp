#pragma once

template <typename T>
class MySharedPtr{
    T* m_data;
    unsigned * m_counter;
    public:
    MySharedPtr(T* ptr = nullptr);
    MySharedPtr(const MySharedPtr& other) noexcept;
    MySharedPtr(MySharedPtr&& other) noexcept;
    ~MySharedPtr();

    MySharedPtr& operator=(const MySharedPtr& other) noexcept;
    MySharedPtr& operator=(MySharedPtr&& other) noexcept;

    T* operator->() noexcept;
    const T* operator->() const noexcept;
    T& operator*() noexcept;
    const T& operator*() const noexcept;

    unsigned use_count() const noexcept{
        return m_counter ? *m_counter : 0;
    }
    T* get() noexcept{
        return m_data;
    }

    const T* get() const noexcept {
        return m_data;
    }
};

template <typename T>
inline MySharedPtr<T>::MySharedPtr(T *ptr) : m_data{ptr}, m_counter{nullptr}
{
    if(m_data)
        m_counter = new unsigned{1};
}

template <typename T>
inline MySharedPtr<T>::MySharedPtr(const MySharedPtr &other) noexcept : m_data{other.m_data}, m_counter{other.m_counter}
{
    if(m_data)
        ++(*m_counter);
}

template <typename T>
inline MySharedPtr<T>::MySharedPtr(MySharedPtr &&other) noexcept : m_data{other.m_data}, m_counter{other.m_counter}
{
    other.m_data = nullptr;
    other.m_counter = nullptr;
}

template <typename T>
inline MySharedPtr<T>::~MySharedPtr()
{
    if(m_counter){
        --(*m_counter);
        if(*m_counter == 0){
            delete m_data;
            delete m_counter;
            m_counter = nullptr;
        }
    }
}

template <typename T>
inline MySharedPtr<T> &MySharedPtr<T>::operator=(const MySharedPtr &other) noexcept
{
    if(m_counter == other.m_counter)
        return *this;

    if(m_counter){
        --(*m_counter);

        if (!(*m_counter)){
            delete m_data;
            delete m_counter;
        } 
    }

    m_data = other.m_data;
    m_counter = other.m_counter;

    if(m_counter)
        ++(*m_counter);

    return *this;
}

template <typename T>
inline MySharedPtr<T> &MySharedPtr<T>::operator=(MySharedPtr &&other) noexcept
{
    if(this == &other)
        return *this;

    if(m_counter){
        --(*m_counter);

        if (!(*m_counter)){
            delete m_data;
            delete m_counter;
        } 
    }

    m_data = other.m_data;
    m_counter = other.m_counter;

    other.m_data = nullptr;
    other.m_counter = nullptr;

    return *this;
}

template <typename T>
T* MySharedPtr<T>::operator->() noexcept{
    return m_data;
}

template <typename T>
const T* MySharedPtr<T>::operator->() const noexcept{
    return m_data;
}

template <typename T>
T& MySharedPtr<T>::operator*() noexcept {
    return *m_data;
}

template <typename T>
const T& MySharedPtr<T>::operator*() const noexcept{
    return *m_data;
}