#!/usr/bin/env python3

# Generate tests for common_return_type with forwarding reference contexts
# In template <class... Args> auto f(Args&&... args), the deduced types are:
# - T, const T, volatile T, const volatile T (from rvalues)
# - T&, const T&, volatile T&, const volatile T& (from lvalues)
# Note: T&& is NOT deduced in forwarding reference contexts

import subprocess
import tempfile
import os

# Possible deduced types in forwarding reference context
type_notations = [
    ('', 'A'),                           # prvalue
    ('&', 'A&'),                         # lvalue
    ('const', 'const A'),                # const prvalue
    ('const&', 'const A&'),              # const lvalue
    ('volatile', 'volatile A'),          # volatile prvalue
    ('volatile&', 'volatile A&'),        # volatile lvalue
    ('cv', 'const volatile A'),          # const volatile prvalue
    ('cv&', 'const volatile A&'),        # const volatile lvalue
]

def run_test(type_strs):
    """Compile and run a test for the given type combination"""
    type_args = ', '.join(type_strs)
    
    code = f"""
#include <type_traits>
#include <iostream>
#include <typeinfo>
#include <cxxabi.h>
#include <stlab/type_traits/common_return_type.hpp>

struct A {{}};

using namespace stlab;

template<typename T>
const char* value_category() {{
    if (std::is_lvalue_reference_v<T>) return "lvalue ref";
    if (std::is_rvalue_reference_v<T>) return "rvalue ref";
    return "prvalue";
}}

template<typename T>
const char* cv_qualifier() {{
    using base = std::remove_reference_t<T>;
    if (std::is_const_v<base> && std::is_volatile_v<base>) return "const volatile";
    if (std::is_const_v<base>) return "const";
    if (std::is_volatile_v<base>) return "volatile";
    return "";
}}

int main() {{
    using result_t = common_return_type_t<{type_args}>;
    
    int status;
    char* demangled = abi::__cxa_demangle(typeid(result_t).name(), nullptr, nullptr, &status);
    std::cout << (status == 0 ? demangled : typeid(result_t).name());
    std::cout << "|" << value_category<result_t>();
    std::cout << "|" << cv_qualifier<result_t>();
    free(demangled);
    
    return 0;
}}
"""
    
    with tempfile.NamedTemporaryFile(mode='w', suffix='.cpp', delete=False) as f:
        f.write(code)
        temp_file = f.name
    
    try:
        # Compile
        exe_file = temp_file.replace('.cpp', '')
        result = subprocess.run(
            ['c++', '-std=c++17', '-I', 'include', temp_file, '-o', exe_file],
            capture_output=True,
            text=True
        )
        
        if result.returncode != 0:
            return None, f"Compilation failed: {result.stderr}"
        
        # Run
        result = subprocess.run([exe_file], capture_output=True, text=True)
        if result.returncode != 0:
            return None, f"Execution failed: {result.stderr}"
        
        # Parse output: "A|prvalue|" or "A|lvalue ref|const"
        output = result.stdout.strip()
        parts = output.split('|')
        
        if len(parts) != 3:
            return None, f"Unexpected output format: {output}"
        
        type_name = parts[0]
        category = parts[1]
        cv = parts[2]
        
        # Build the result type string
        result_type = ""
        if cv:
            result_type = cv + " A"
        else:
            result_type = "A"
            
        if category == "lvalue ref":
            result_type += "&"
        elif category == "rvalue ref":
            result_type += "&&"
        
        return result_type, None
        
    finally:
        # Cleanup
        if os.path.exists(temp_file):
            os.unlink(temp_file)
        if os.path.exists(exe_file):
            os.unlink(exe_file)

print("// Generated tests for common_return_type with forwarding references")
print("// In template <class... Args> auto f(Args&&... args), Args can be:")
print("//   T, const T, volatile T, const volatile T (from rvalues)")
print("//   T&, const T&, volatile T&, const volatile T& (from lvalues)")
print()

# For manageable test generation, let's focus on the most common cases:
# - Plain T and T&
# - const T and const T&
# Then add a few volatile cases as examples

common_types = [
    ('', 'A'),                           # prvalue
    ('&', 'A&'),                         # lvalue
    ('const', 'const A'),                # const prvalue
    ('const&', 'const A&'),              # const lvalue
]

print("TEST_CASE(\"common_return_type - single argument with forwarding\") {")
print("    // Single argument cases")
print()
for notation, type_str in common_types:
    result, error = run_test([type_str])
    if error:
        print(f"    // Error for {type_str}: {error}")
    else:
        print(f"    // {type_str} -> {result}")
        print(f"    static_assert(std::is_same_v<common_return_type_t<{type_str}>, {result}>);")
        print()
print("    CHECK(true);")
print("}")
print()

print("TEST_CASE(\"common_return_type - two arguments with forwarding\") {")
print("    // Two argument cases")
print()
for not1, type1 in common_types:
    for not2, type2 in common_types:
        result, error = run_test([type1, type2])
        if error:
            print(f"    // Error for {type1}, {type2}: {error}")
        else:
            print(f"    // {type1}, {type2} -> {result}")
            print(f"    static_assert(std::is_same_v<common_return_type_t<{type1}, {type2}>, {result}>);")
            print()
print("    CHECK(true);")
print("}")
print()

print("TEST_CASE(\"common_return_type - three arguments with forwarding\") {")
print("    // Three argument cases (sample)")
print()

# For 3 arguments, that's 4^3 = 64 cases. Let's do all of them for completeness
for not1, type1 in common_types:
    for not2, type2 in common_types:
        for not3, type3 in common_types:
            result, error = run_test([type1, type2, type3])
            if error:
                print(f"    // Error for {type1}, {type2}, {type3}: {error}")
            else:
                print(f"    // {type1}, {type2}, {type3} -> {result}")
                print(f"    static_assert(std::is_same_v<common_return_type_t<{type1}, {type2}, {type3}>, {result}>);")
                print()

print("    CHECK(true);")
print("}")
print()

# Add a few volatile cases as examples
print("TEST_CASE(\"common_return_type - cv qualifiers\") {")
print("    // Additional cases with volatile and const volatile qualifiers")
print()

cv_examples = [
    (['volatile A'], 'Single volatile prvalue'),
    (['volatile A&'], 'Single volatile lvalue'),
    (['const volatile A'], 'Single const volatile prvalue'),
    (['const volatile A&'], 'Single const volatile lvalue'),
    (['A', 'volatile A'], 'Mixed plain and volatile'),
    (['A&', 'volatile A&'], 'Mixed plain and volatile lvalues'),
    (['const A', 'volatile A'], 'Mixed const and volatile'),
    (['const A&', 'volatile A&'], 'Mixed const and volatile lvalues'),
]

for types, description in cv_examples:
    result, error = run_test(types)
    if error:
        print(f"    // Error for {', '.join(types)}: {error}")
    else:
        print(f"    // {description}: {', '.join(types)} -> {result}")
        print(f"    static_assert(std::is_same_v<common_return_type_t<{', '.join(types)}>, {result}>);")
        print()

print("    CHECK(true);")
print("}")
