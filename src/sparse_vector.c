#include "sparse_vector.h"
#include <stdlib.h>
#include <string.h>



struct sparse_vector {
    size_t length;      // общая длина вектора
    size_t capacity;    // вместимость массивов
    size_t nnz;         // количество ненулевых элементов
    size_t* indices;    // массив индексов (отсортирован)
    double* values;     // массив значений
};



// бинарный поиск индекса, возвращает позицию для вставки
static int find_index(const sparse_vector_t* sv, size_t index, size_t* pos) {
    if (!sv || !pos) return SV_ERROR_NULL_PTR;
    
    size_t left = 0, right = sv->nnz;
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (sv->indices[mid] < index) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    *pos = left;
    
    // проверяем, нашли ли точно
    if (left < sv->nnz && sv->indices[left] == index) {
        return SV_OK;
    }
    return SV_ERROR_NOT_FOUND;
}

// вставка элемента в массивы (с расширением при необходимости)
static sv_error_t insert_element(sparse_vector_t* sv, size_t pos, size_t index, double value) {
    // расширяем массивы, если нужно
    if (sv->nnz >= sv->capacity) {
        size_t new_capacity = sv->capacity == 0 ? 4 : sv->capacity * 2;
        size_t* new_indices = realloc(sv->indices, new_capacity * sizeof(size_t));
        double* new_values = realloc(sv->values, new_capacity * sizeof(double));
        
        if (!new_indices || !new_values) {
            if (new_indices) free(new_indices);
            if (new_values) free(new_values);
            return SV_ERROR_MEMORY;
        }
        
        sv->indices = new_indices;
        sv->values = new_values;
        sv->capacity = new_capacity;
    }
    
    // сдвигаем элементы вправо
    if (pos < sv->nnz) {
        memmove(&sv->indices[pos + 1], &sv->indices[pos], (sv->nnz - pos) * sizeof(size_t));
        memmove(&sv->values[pos + 1], &sv->values[pos], (sv->nnz - pos) * sizeof(double));
    }
    
    sv->indices[pos] = index;
    sv->values[pos] = value;
    sv->nnz++;
    return SV_OK;
}

// удаление элемента из массивов
static void remove_element(sparse_vector_t* sv, size_t pos) {
    if (pos < sv->nnz - 1) {
        memmove(&sv->indices[pos], &sv->indices[pos + 1], (sv->nnz - pos - 1) * sizeof(size_t));
        memmove(&sv->values[pos], &sv->values[pos + 1], (sv->nnz - pos - 1) * sizeof(double));
    }
    sv->nnz--;
}



// создаёт новый вектор
sparse_vector_t* sv_create(size_t length) {
    if (length == 0) return NULL;
    
    sparse_vector_t* sv = malloc(sizeof(sparse_vector_t));
    if (!sv) return NULL;
    
    sv->length = length;
    sv->capacity = 0;
    sv->nnz = 0;
    sv->indices = NULL;
    sv->values = NULL;
    
    return sv;
}

// освобождает память
void sv_free(sparse_vector_t* sv) {
    if (sv) {
        free(sv->indices);
        free(sv->values);
        free(sv);
    }
}

// устанавливает значение
sv_error_t sv_set(sparse_vector_t* sv, size_t index, double value) {
    if (!sv) return SV_ERROR_NULL_PTR;
    if (index >= sv->length) return SV_ERROR_INVALID_INDEX;
    
    size_t pos;
    int found = find_index(sv, index, &pos);
    
    // если значение 0 - удаляем элемент
    if (value == 0.0) {
        if (found == SV_OK) {
            remove_element(sv, pos);
        }
        return SV_OK;
    }
    
    // если элемент уже есть - обновляем
    if (found == SV_OK) {
        sv->values[pos] = value;
    } else {
        // иначе вставляем новый
        return insert_element(sv, pos, index, value);
    }
    
    return SV_OK;
}

// получает значение
sv_error_t sv_get(const sparse_vector_t* sv, size_t index, double* out_value) {
    if (!sv || !out_value) return SV_ERROR_NULL_PTR;
    if (index >= sv->length) return SV_ERROR_INVALID_INDEX;
    
    size_t pos;
    if (find_index(sv, index, &pos) == SV_OK) {
        *out_value = sv->values[pos];
    } else {
        *out_value = 0.0;  // отсутствующие элементы = 0
    }
    
    return SV_OK;
}

// скалярное произведение
sv_error_t sv_dot_product(const sparse_vector_t* a, const sparse_vector_t* b, double* result) {
    if (!a || !b || !result) return SV_ERROR_NULL_PTR;
    if (a->length != b->length) return SV_ERROR_SIZE_MISMATCH;
    
    double sum = 0.0;
    size_t i = 0, j = 0;
    
    // проходим по обоим векторам одновременно (как при слиянии)
    while (i < a->nnz && j < b->nnz) {
        if (a->indices[i] < b->indices[j]) {
            i++;
        } else if (a->indices[i] > b->indices[j]) {
            j++;
        } else {
            // индексы совпадают ? умножаем
            sum += a->values[i] * b->values[j];
            i++;
            j++;
        }
    }
    
    *result = sum;
    return SV_OK;
}

// сложение векторов
sv_error_t sv_add(const sparse_vector_t* a, const sparse_vector_t* b, sparse_vector_t** result) {
    if (!a || !b || !result) return SV_ERROR_NULL_PTR;
    if (a->length != b->length) return SV_ERROR_SIZE_MISMATCH;
    
    sparse_vector_t* sum = sv_create(a->length);
    if (!sum) return SV_ERROR_MEMORY;
    
    size_t i = 0, j = 0;
    
    // собираем все индексы из обоих векторов
    while (i < a->nnz || j < b->nnz) {
        size_t idx;
        double val_a = 0.0, val_b = 0.0;
        
        // берём следующий индекс из a или b (который меньше)
        if (j >= b->nnz || (i < a->nnz && a->indices[i] < b->indices[j])) {
            idx = a->indices[i];
            val_a = a->values[i];
            i++;
        } else if (i >= a->nnz || (j < b->nnz && b->indices[j] < a->indices[i])) {
            idx = b->indices[j];
            val_b = b->values[j];
            j++;
        } else {
            // индексы совпадают
            idx = a->indices[i];
            val_a = a->values[i];
            val_b = b->values[j];
            i++;
            j++;
        }
        
        double sum_val = val_a + val_b;
        if (sum_val != 0.0) {
            sv_set(sum, idx, sum_val);
        }
    }
    
    *result = sum;
    return SV_OK;
}

// преобразование в плотный массив
sv_error_t sv_to_dense(const sparse_vector_t* sv, double** out_array) {
    if (!sv || !out_array) return SV_ERROR_NULL_PTR;
    
    // выделяем массив и заполняем нулями
    double* dense = calloc(sv->length, sizeof(double));
    if (!dense) return SV_ERROR_MEMORY;
    
    // заполняем ненулевые элементы
    for (size_t i = 0; i < sv->nnz; i++) {
        dense[sv->indices[i]] = sv->values[i];
    }
    
    *out_array = dense;
    return SV_OK;
}

// возвращает длину вектора
size_t sv_length(const sparse_vector_t* sv) {
    return sv ? sv->length : 0;
}

// возвращает количество ненулевых элементов
size_t sv_nonzero_count(const sparse_vector_t* sv) {
    return sv ? sv->nnz : 0;
}