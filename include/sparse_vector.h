#ifndef SPARSE_VECTOR_H
#define SPARSE_VECTOR_H

#include <stddef.h>

// коды ошибок
typedef enum {
    SV_OK = 0,                  // успех
    SV_ERROR_NULL_PTR,          // передан NULL указатель
    SV_ERROR_INVALID_INDEX,     // индекс за пределами вектора
    SV_ERROR_SIZE_MISMATCH,     // размеры векторов не совпадают
    SV_ERROR_MEMORY,            // ошибка выделения памяти
    SV_ERROR_NOT_FOUND          // элемент не найден
} sv_error_t;

// скрытая структура (пользователь не видит внутренности)
typedef struct sparse_vector sparse_vector_t;


// создаёт пустой вектор заданной длины
sparse_vector_t* sv_create(size_t length);

// удаляет вектор и всю его память
void sv_free(sparse_vector_t* sv);

// устанавливает значение по индексу (если 0 - удаляет элемент)
sv_error_t sv_set(sparse_vector_t* sv, size_t index, double value);

// получает значение по индексу (для отсутствующих возвращает 0)
sv_error_t sv_get(const sparse_vector_t* sv, size_t index, double* out_value);



// скалярное произведение двух векторов
sv_error_t sv_dot_product(const sparse_vector_t* a, const sparse_vector_t* b, double* result);

// сложение двух векторов (результат - новый вектор)
sv_error_t sv_add(const sparse_vector_t* a, const sparse_vector_t* b, sparse_vector_t** result);

// преобразование в плотный массив (нужно будет освободить через free)
sv_error_t sv_to_dense(const sparse_vector_t* sv, double** out_array);



// возвращает длину вектора
size_t sv_length(const sparse_vector_t* sv);

// возвращает количество ненулевых элементов
size_t sv_nonzero_count(const sparse_vector_t* sv);

#endif