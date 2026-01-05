#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// Hash function used in the original code
unsigned int hash_function(const char* param_1) {
    unsigned int local_8 = 0x1505;
    while (*param_1 != '\0') {
        local_8 = (local_8 << 5) + local_8 + (unsigned int)*param_1;
        param_1++;
    }
    return local_8;
}

int main() {
    // Provided hashes
    std::vector<unsigned int> target_hashes = {
        0x8D3E1A2B, 0x45C48C1A, 0x7A6B8F9C, 0xE4DA3B7F,
        0x1679091C, 0x8FA14CDD, 0x45C48C1A, 0x7A6B8F9C
    };

    // List of possible API names (functions from advapi32.dll)
    std::vector<std::string> api_names = {
        "CreateProcessA", "GetProcAddress", "LoadLibraryA", "CloseHandle",
        "OpenProcess", "GetLastError", "RegOpenKeyExA", "CreateEventA",
        "TerminateProcess", "RegSetValueExA", "RegQueryValueExA"
    };

    // Map for tracking which hash corresponds to which API
    std::unordered_map<unsigned int, std::string> hash_to_api;

    // Iterate through API names and compute their hashes
    for (const auto& api : api_names) {
        unsigned int hash_value = hash_function(api.c_str());
        hash_to_api[hash_value] = api;
    }

    // Now, match the provided hashes to the API names
    for (size_t i = 0; i < target_hashes.size(); i++) {
        unsigned int target_hash = target_hashes[i];
        if (hash_to_api.find(target_hash) != hash_to_api.end()) {
            std::cout << "Hash 0x" << std::hex << target_hash << " corresponds to API: "
                << hash_to_api[target_hash] << std::endl;
        }
        else {
            std::cout << "Hash 0x" << std::hex << target_hash << " does not match any known API name." << std::endl;
        }
    }

    return 0;
}
