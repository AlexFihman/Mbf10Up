// mbf_stat.hpp
#pragma once

#include <vector>
#include <cstdint>
#include <optional>

class MbfStat {
private:
    int dim;
    int size;
    std::vector<uint8_t> values;
    mutable std::optional<int> cachedHashCode;

public:
    explicit MbfStat(int dim_) : dim(dim_), size(1 << dim_), values((1 << dim_), 0) {}

    MbfStat() : MbfStat(13) {}

    static MbfStat CreateFromBytes(const std::vector<uint8_t>& buffer, int currentLevel) {
        MbfStat result;
        for (int i = 0; i < currentLevel; ++i) {
            int val = buffer[i * 2] | (buffer[i * 2 + 1] << 8);
            result.flip(val);
        }
        return result;
    }

    std::vector<uint8_t> toBytes() const {
        std::vector<uint8_t> result;
        for (int i = 0; i < size; ++i) {
            if (values[i]) {
                result.push_back(static_cast<uint8_t>(i & 0xFF));
                result.push_back(static_cast<uint8_t>((i >> 8) & 0xFF));
            }
        }
        return result;
    }

    bool isMinCnf(int val) const {
        if (values[val]) return false;

        int mask = 1;
        for (int i = 0; i < dim; ++i, mask <<= 1) {
            int neighbor = val ^ mask;
            if ((neighbor < val && !values[neighbor]) ||
                (neighbor > val && values[neighbor])) {
                return false;
            }
        }
        return true;
    }

    std::vector<int> getMinCnf() const {
        std::vector<int> result;
        for (int i = 0; i < size; ++i) {
            if (isMinCnf(i)) {
                result.push_back(i);
            }
        }
        return result;
    }

    void flip(int val) {
        if (val >= 0 && val < size) {
            values[val] ^= 1;
            cachedHashCode.reset();
        }
    }

    static MbfStat copy(const MbfStat& origin) {
        MbfStat clone(origin.dim);
        clone.values = origin.values;
        return clone;
    }

    bool operator==(const MbfStat& other) const {
        return dim == other.dim && values == other.values;
    }

    int hashCode() const {
        if (cachedHashCode.has_value()) return cachedHashCode.value();
        int result = dim;
        for (int i = 0; i < size; ++i) {
            if (values[i]) result = 31 * result + i;
        }
        cachedHashCode = result;
        return result;
    }
};
