# Vector<T> class design considerations
- The nature of the linear algebra operations are likely to of the types of `map` and `reduce`, so maybe we can consider SIMD as an optimization
- Typically, the size should not be change throughout the calculations, so we can use the array datatype.

# 1. Data Members
- Pointer to heap memory of type `T*`
- Size of `Vector<T>` object of type `std:size_t`

# 2. Ownership Model
- The `Vector<T>` object should own the heap memory, when the object is destroyed, the memory should be freed. When the `Vector<T>` object is copied, then we should allocate new heap memory and copy the values from within the original object over. When the object is moved, we can just copy the pointer value over to the next object and null out the variable of the original object.
- `Vector<double> a(3)`
    - `a` should have a pointer to an `double` array and also the size of that array.
- `Vector<b> b = a;`
    - A new object `b` will be created with an `double` array of the same size and values as `a`.
- `Vector<double> c = std::move(a);`
    - A new object `c` will be created and point to the `double` array of `a`, and `a`'s pointer will be null-ed out.

# 3. Rule of Five
- Destructor (`~`): This should free the allocated heap memory
- Copy Constructor (`Vector<T>(const Vector<T>& other)`): This should allocate another `Vector<T>` of the same size and initialize the values of that to the current object's values.
- Copy Assignment Operator (`Vector<T>& operator=(Vector<T> other)`): We can make use of the copy-and-swap idiom in C++ to handle this. If we take in the argument by value, the compiler would call the copy constructor to create the the `other` object, and then we can do the swap (this elegantly handles the dimension mismatch + self-assignment edge case) and then when the function ends, the created `other` object goes out of scope and free-ing of the resources are handled by the destructor.
- Move Constructor (`Vector<T>(Vector<T>&& other)`): This would copy the pointer address of the other object into the current one, and also replace the number of elements, while null-ing out and zeroing the other fields in the other object.
- Move Assignment Operator (`Vector<T>& operator=(Vectror<T>&& other)`): We can swap the pointers and number of elements for both objects. This is a good approach because swapping pointers and values is efficient and that when the other object goes out of scope, the resources will be freed along with it.

# 4. Operator return types
- The `+` (`Vector<T> operator+(const Vector<T>& a, const Vector<T>& b)`) operator should return a `Vector<T>` object as well, same size as the input vectors `a` and `b`. `a` and `b` should be of the same size as well. It should be by value.
- Since the result object is newly created, it is either a local variable on the stack or created on the heap. If we were to return it by reference, then for the case of the local variable, it would be a dangling reference and for the case of the heap allocated variable, it is unclear who will call `delete` on it.
- Inputs `a` and `b` should be `const` references as well since we only need to read from them and should not modify them.

- The `+=` (`Vector<T>& operator+=(const Vector<T>& a)`) operator should return a reference. We could implement `operator+` with `operator+=` if we allow `a` to be non-`const`.
- If we implement `operator+` with `operator+=`, then what would happen is that we need to first create a result vector via the copy constructor, then call the `operator+=` on it. However, there is also the modern version where `Vector<T> operator+(Vector<T> lhs, const Vector<T>& rhs)` where we don't call the copy constructor explicitly and if there are "chained" operations (e.g. `(a + b) + c`), the compiler would optimize out the temp objects by not copying it and instead doing a move.

# 5. Error handling
- I think assert checks will be more performant because they are stripped out in the Release build. I think to maximize performance, we can go for asserts.
- Dimensions mismatch: I think throwing exceptions will be better because it may silently give wrong results if we do not check for this and the user makes an error during runtime.
- Out-of-bounds `operator[]`: I think we can follow standard library convention to only have asserts. `at()` can throw since we are a library and the user can decide if they want to use a safer version of element access, but at least the performant version is available as well.
- Debug vs Release: I think we can keep the `assert()` checks in Debug builds because this is supposed to be a high performance linear algebra so I think it is an ok tradeoff to make, the users can still run the debug build to check if their code is sound.

# 6. `const` correctness
- `size()`: Should be `const`, we are only reading data.
- `data()`: We will need 2 versions, one for the read-only `operator[]` and the other for the read-write
- `operator[]`: We can have 2 versions, one for read-only (need `const`) and one for read-write (don't need `const`).
- `begin()` and `end()`: We will need both `const` (`cbegin()` and `cend()`) and non-`const`. The `const` variant is for users to make sure they will not modify any elements of the object during iteration.
- `dot()`: Should not modify input vectors

# 7. Iterator design
- `begin()` and `end()` should return a pointer of type `T*`. We get all standard algorithms for free when we do this.

# 8. Constructor Design
- A default constructed `Vector<>T` should have 0 elements and null pointer for data.
- A vector constructed with just length can be uninitialized for performance, we assume that the user should know to fill it up with the correct vlaues before using it.
- An initializer list should have type `std::initializer_list<T>`.

# 9. `operator<<` formating
- I think I will use `[1.0, 2.0, 3.0]` but if it exceeds a certain length, we can only show the first `N` and last `M`

# 10. Dot product API
- I think `dot(a, b)` is the clearest to as `a * b` would confuse with scalar multiplication and compared to `a.dot(b)`, is it more obvious that a new result scalar of type `T` is returned.