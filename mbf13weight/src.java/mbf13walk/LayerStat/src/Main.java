import java.io.*;
import java.time.LocalDateTime;
import java.util.*;

public class Main {

    private static final String DATA_DIR = "C:\\data\\mbf13weight\\";

    public static void main(String[] args) {
        //final int maxWeight = 10;
        //Map<Integer, Set<MbfStat>> levels = new HashMap<>(maxWeight + 1);
        //for (int i = 0; i <= maxWeight; i++) {
        //    levels.put(i, new LinkedHashSet<>());
        //}
        int currentLevel = 13;
        /*
        try {
            FileOutputStream fos = new FileOutputStream(DATA_DIR + "mbf13weight_" + (currentLevel + 1) + ".bin", true);

            MbfStat root = new MbfStat();
            for (int bit : root.getMinCnf()) {
                MbfStat modified = MbfStat.copy(root);
                modified.flip(bit);
                byte[] data = modified.toBytes();
                try {
                    fos.write(data);
                } catch (IOException e) {
                    e.printStackTrace();
                }
            }

            fos.close();
        } catch (IOException ex) {
            ex.printStackTrace();
        }
        */

        //levels.get(0).add(root);



        if (currentLevel > 0) {
            try {
                //load existing states from file
                System.out.println("Loading existing states from file...");
                System.out.println(LocalDateTime.now());
                String fileName = DATA_DIR + "mbf13weight_" + currentLevel + ".out";
                File file = new File(fileName);
                FileOutputStream fos = new FileOutputStream(DATA_DIR + "mbf13weight_" + (currentLevel + 1) + ".bin", true);
                FileInputStream fis = new FileInputStream(file);
                byte[] buffer = new byte[currentLevel * 2];
                int bytesRead;

                while ((bytesRead = fis.read(buffer)) != -1) {
                    // If bytesRead < chunkSize, buffer only partially filled
                    // You may want to process only the valid part:
                    MbfStat m = MbfStat.CreateFromBytes(buffer, currentLevel);

                    for (int bit : m.getMinCnf()) {
                        MbfStat modified = MbfStat.copy(m);
                        modified.flip(bit);
                        byte[] data = modified.toBytes();
                        fos.write(data);
                    }
                }
                fis.close();
                fos.close();
                System.out.println(LocalDateTime.now());
            } catch (IOException e) {
                e.printStackTrace();
            }
        }


//        for (int weight = 0; weight < maxWeight; weight++) {
//            Set<MbfStat> currentLevel = levels.get(weight);
//            Set<MbfStat> nextLevel = levels.get(weight + 1);
//
//            for (MbfStat state : currentLevel) {
//                for (int m : state.getMinCnf()) {
//                    MbfStat modified = MbfStat.copy(state);
//                    modified.flip(m);
//                    nextLevel.add(modified);  // Set deduplicates for us
//                }
//            }
//
//            System.out.printf("Weight %d → %d states%n", weight + 1, nextLevel.size());
//            System.out.println(LocalDateTime.now());
//        }
    }
}
