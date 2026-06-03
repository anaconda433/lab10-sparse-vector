#include "sparse_vector.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>

// проверка: создание и удаление вектора
void test_create_free(void) {
    printf("Test 1: Create/Free... ");
    
    sparse_vector_t* sv = sv_create(10);
    assert(sv != NULL);                 // должен создаться
    assert(sv_length(sv) == 10);        // длина 10
    assert(sv_nonzero_count(sv) == 0);  // ненулевых нет
    sv_free(sv);
    
    printf("OK\n");
}

// проверка: установка и получение значений
void test_set_get(void) {
    printf("Test 2: Set/Get... ");
    
    sparse_vector_t* sv = sv_create(5);
    double val;
    
    sv_set(sv, 0, 1.5);    // ставим 1.5 на индекс 0
    sv_set(sv, 2, 3.7);    // ставим 3.7 на индекс 2
    sv_set(sv, 4, -2.0);   // ставим -2.0 на индекс 4
    
    // проверяем значения
    sv_get(sv, 0, &val); assert(fabs(val - 1.5) < 1e-9);
    sv_get(sv, 1, &val); assert(fabs(val - 0.0) < 1e-9);
    sv_get(sv, 2, &val); assert(fabs(val - 3.7) < 1e-9);
    sv_get(sv, 3, &val); assert(fabs(val - 0.0) < 1e-9);
    sv_get(sv, 4, &val); assert(fabs(val + 2.0) < 1e-9);
    
    assert(sv_nonzero_count(sv) == 3);
    
    // удаляем элемент (ставим 0)
    sv_set(sv, 2, 0.0);
    assert(sv_nonzero_count(sv) == 2);
    sv_get(sv, 2, &val); assert(fabs(val - 0.0) < 1e-9);
    
    sv_free(sv);
    printf("OK\n");
}

// проверка: скалярное произведение
void test_dot_product(void) {
    printf("Test 3: Dot product... ");
    
    sparse_vector_t* a = sv_create(6);
    sparse_vector_t* b = sv_create(6);
    double result;
    
    sv_set(a, 0, 1.0);
    sv_set(a, 2, 2.0);
    sv_set(a, 4, 3.0);
    
    sv_set(b, 1, 4.0);
    sv_set(b, 3, 5.0);
    sv_set(b, 4, 3.0);
    
    sv_dot_product(a, b, &result);
    assert(fabs(result - 9.0) < 1e-9);
    
    sv_free(a);
    sv_free(b);
    printf("OK\n");
}

// проверка: сложение векторов
void test_add(void) {
    printf("Test 4: Add vectors... ");
    
    sparse_vector_t* a = sv_create(5);
    sparse_vector_t* b = sv_create(5);
    sparse_vector_t* sum = NULL;
    double val;
    
    sv_set(a, 0, 1.0);
    sv_set(a, 2, 3.0);
    sv_set(a, 4, 5.0);
    
    sv_set(b, 1, 2.0);
    sv_set(b, 2, 1.0);
    sv_set(b, 3, 4.0);
    
    sv_add(a, b, &sum);
    
    sv_get(sum, 0, &val); assert(fabs(val - 1.0) < 1e-9);
    sv_get(sum, 1, &val); assert(fabs(val - 2.0) < 1e-9);
    sv_get(sum, 2, &val); assert(fabs(val - 4.0) < 1e-9);
    sv_get(sum, 3, &val); assert(fabs(val - 4.0) < 1e-9);
    sv_get(sum, 4, &val); assert(fabs(val - 5.0) < 1e-9);
    
    sv_free(a);
    sv_free(b);
    sv_free(sum);
    printf("OK\n");
}

// проверка: преобразование в плотный массив
void test_to_dense(void) {
    printf("Test 5: To dense... ");
    
    sparse_vector_t* sv = sv_create(4);
    sv_set(sv, 0, 1.0);
    sv_set(sv, 2, 3.0);
    
    double* dense = NULL;
    sv_to_dense(sv, &dense);
    
    assert(fabs(dense[0] - 1.0) < 1e-9);
    assert(fabs(dense[1] - 0.0) < 1e-9);
    assert(fabs(dense[2] - 3.0) < 1e-9);
    assert(fabs(dense[3] - 0.0) < 1e-9);
    
    free(dense);
    sv_free(sv);
    printf("OK\n");
}

// проверка: обработка ошибок
void test_error_handling(void) {
    printf("Test 6: Error handling... ");
    
    sparse_vector_t* sv = sv_create(3);
    double val;
    
    assert(sv_set(NULL, 0, 1.0) == SV_ERROR_NULL_PTR);
    assert(sv_get(NULL, 0, &val) == SV_ERROR_NULL_PTR);
    assert(sv_set(sv, 10, 1.0) == SV_ERROR_INVALID_INDEX);
    
    sparse_vector_t* sv2 = sv_create(5);
    double res;
    assert(sv_dot_product(sv, sv2, &res) == SV_ERROR_SIZE_MISMATCH);
    
    sv_free(sv);
    sv_free(sv2);
    printf("OK\n");
}



int main(void) {
    printf("\n=== Running C tests ===\n\n");
    
    test_create_free();
    test_set_get();
    test_dot_product();
    test_add();
    test_to_dense();
    test_error_handling();
    
    printf("\n=== All C tests passed! ===\n");
    return 0;
}