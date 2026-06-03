#!/usr/bin/env python3


import ctypes
import os

# загружаем библиотеку
lib_path = os.path.join(os.path.dirname(__file__), '..', 'libsparse.dll')
lib = ctypes.CDLL(lib_path)

# пустой класс для opaque pointer
class SparseVector(ctypes.Structure):
    pass

# описываем типы аргументов функций
lib.sv_create.argtypes = [ctypes.c_size_t]
lib.sv_create.restype = ctypes.POINTER(SparseVector)

lib.sv_free.argtypes = [ctypes.POINTER(SparseVector)]
lib.sv_free.restype = None

lib.sv_set.argtypes = [ctypes.POINTER(SparseVector), ctypes.c_size_t, ctypes.c_double]
lib.sv_set.restype = ctypes.c_int

lib.sv_get.argtypes = [ctypes.POINTER(SparseVector), ctypes.c_size_t, ctypes.POINTER(ctypes.c_double)]
lib.sv_get.restype = ctypes.c_int

lib.sv_dot_product.argtypes = [ctypes.POINTER(SparseVector), ctypes.POINTER(SparseVector), ctypes.POINTER(ctypes.c_double)]
lib.sv_dot_product.restype = ctypes.c_int

lib.sv_add.argtypes = [ctypes.POINTER(SparseVector), ctypes.POINTER(SparseVector), ctypes.POINTER(ctypes.POINTER(SparseVector))]
lib.sv_add.restype = ctypes.c_int

lib.sv_to_dense.argtypes = [ctypes.POINTER(SparseVector), ctypes.POINTER(ctypes.POINTER(ctypes.c_double))]
lib.sv_to_dense.restype = ctypes.c_int

lib.sv_length.argtypes = [ctypes.POINTER(SparseVector)]
lib.sv_length.restype = ctypes.c_size_t

lib.sv_nonzero_count.argtypes = [ctypes.POINTER(SparseVector)]
lib.sv_nonzero_count.restype = ctypes.c_size_t


def test_python():
    print("\n=== Running Python tests ===\n")
    
    # тест 1: создание и установка значений
    print("Test 1: Create and set values...")
    
    sv = lib.sv_create(10)
    assert lib.sv_length(sv) == 10
    assert lib.sv_nonzero_count(sv) == 0
    
    lib.sv_set(sv, 0, 1.5)
    lib.sv_set(sv, 3, 2.5)
    lib.sv_set(sv, 7, -1.0)
    
    assert lib.sv_nonzero_count(sv) == 3
    
    val = ctypes.c_double()
    lib.sv_get(sv, 0, ctypes.byref(val))
    assert abs(val.value - 1.5) < 1e-9
    lib.sv_get(sv, 5, ctypes.byref(val))
    assert abs(val.value - 0.0) < 1e-9  # 0 по умолчанию
    
    lib.sv_free(sv)
    print("OK")
    
    # тест 2: скалярное произведение
    print("Test 2: Dot product...")
    
    a = lib.sv_create(5)
    b = lib.sv_create(5)
    
    lib.sv_set(a, 0, 1.0)
    lib.sv_set(a, 2, 2.0)
    lib.sv_set(a, 4, 3.0)
    
    lib.sv_set(b, 1, 4.0)
    lib.sv_set(b, 3, 5.0)
    lib.sv_set(b, 4, 3.0)
    
    result = ctypes.c_double()
    lib.sv_dot_product(a, b, ctypes.byref(result))
    assert abs(result.value - 9.0) < 1e-9  # 1*0 + 0*4 + 2*0 + 0*5 + 3*3 = 9
    
    lib.sv_free(a)
    lib.sv_free(b)
    print("OK")
    
    # тест 3: сложение векторов
    print("Test 3: Vector addition...")
    
    a = lib.sv_create(5)
    b = lib.sv_create(5)
    
    lib.sv_set(a, 0, 1.0)
    lib.sv_set(a, 2, 3.0)
    
    lib.sv_set(b, 1, 2.0)
    lib.sv_set(b, 2, 1.0)
    
    sum_vec = ctypes.POINTER(SparseVector)()
    lib.sv_add(a, b, ctypes.byref(sum_vec))
    
    lib.sv_get(sum_vec, 0, ctypes.byref(val))
    assert abs(val.value - 1.0) < 1e-9
    lib.sv_get(sum_vec, 1, ctypes.byref(val))
    assert abs(val.value - 2.0) < 1e-9
    lib.sv_get(sum_vec, 2, ctypes.byref(val))
    assert abs(val.value - 4.0) < 1e-9
    
    lib.sv_free(a)
    lib.sv_free(b)
    lib.sv_free(sum_vec)
    print("OK")
    
    # тест 4: преобразование в плотный массив
    print("Test 4: To dense array...")
    
    sv = lib.sv_create(4)
    lib.sv_set(sv, 0, 1.0)
    lib.sv_set(sv, 2, 3.0)
    
    dense_ptr = ctypes.POINTER(ctypes.c_double)()
    lib.sv_to_dense(sv, ctypes.byref(dense_ptr))
    
    # получаем значения
    dense = [dense_ptr[i] for i in range(lib.sv_length(sv))]
    assert abs(dense[0] - 1.0) < 1e-9
    assert abs(dense[1] - 0.0) < 1e-9
    assert abs(dense[2] - 3.0) < 1e-9
    assert abs(dense[3] - 0.0) < 1e-9
    
    lib.sv_free(sv)
    print("OK")
    
    print("\n=== All Python tests passed! ===\n")


if __name__ == "__main__":
    test_python()