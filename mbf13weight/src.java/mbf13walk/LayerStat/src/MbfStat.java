import java.util.BitSet;
import java.util.List;

public class MbfStat {
    private final int dim;
    private final int size;
    private final BitSet values;
    private Integer cachedHashCode = null;

    public MbfStat(int dim) {
        this.dim = dim;
        this.size = 1 << dim;
        this.values = new BitSet(size);
    }

    public MbfStat() {
        this(13);
    }

    public static MbfStat CreateFromBytes(byte[] buffer, int currentLevel) {
        MbfStat result = new MbfStat();

        for (int i = 0; i < currentLevel; i++) {
            int val = (buffer[i * 2] & 0xFF) | ((buffer[i * 2 + 1] & 0xFF) << 8);
            result.flip(val);
        }
        return result;
    }

    public byte[] toBytes() {
        List<Integer> setBits = new java.util.ArrayList<>();
        for (int i = 0; i < size; i++) {
            if (values.get(i))
                setBits.add(i);
        }
        byte[] result = new byte[setBits.size() * 2];
        for (int i = 0; i < setBits.size(); i++) {
            int val = setBits.get(i);
            result[i * 2] = (byte) (val & 0xFF);
            result[i * 2 + 1] = (byte) ((val >> 8) & 0xFF);
        }
        return result;
    }

    // Fast check if `val` is minimal CNF (no lower neighbor is off, no higher neighbor is on)
    public boolean isMinCnf(int val) {
        if (values.get(val)) return false;

        int mask = 1;
        for (int i = 0; i < dim; i++, mask <<= 1) {
            int neighbor = val ^ mask;
            if ((neighbor < val && !values.get(neighbor)) ||
                    (neighbor > val && values.get(neighbor))) {
                return false;
            }
        }
        return true;
    }

    public int[] getMinCnf() {
        int[] tmp = new int[size];
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (isMinCnf(i)) {
                tmp[count++] = i;
            }
        }
        int[] result = new int[count];
        System.arraycopy(tmp, 0, result, 0, count);
        return result;
    }

    public void flip(int val) {
        values.flip(val);
        cachedHashCode = null; // Invalidate cached hash
    }

    public static MbfStat copy(MbfStat origin) {
        MbfStat clone = new MbfStat(origin.dim);
        clone.values.or(origin.values); // clone bitset
        return clone;
    }

    @Override
    public int hashCode() {
        if (cachedHashCode != null) return cachedHashCode;

        int result = dim;
        for (int i = values.nextSetBit(0); i >= 0; i = values.nextSetBit(i + 1)) {
            result = 31 * result + i;
        }
        cachedHashCode = result;
        return result;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) return true;
        if (!(obj instanceof MbfStat other)) return false;
        return this.dim == other.dim && this.values.equals(other.values);
    }
}
