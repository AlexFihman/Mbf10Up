import java.io.BufferedReader;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.util.HashMap;
import java.util.Map;

//TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or
// click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
public class Main {

    public static void main(String[] args) {

        double[] results = new double[4096 + 6];

        results[0] = 1e-300;
        results[1] = 1e-300;
        results[2] = 13e-300;
        results[3] = 78e-300;
        results[4] = 364e-300;

        for (int fileNo = 0; fileNo <= 4096; fileNo++) {
            //System.out.println("File No: " + fileNo);


            String fileName = "C:\\data\\browse13\\mbf." + fileNo + ".txt";

            Map<Integer, Double> map = new HashMap<>();
            Map<Integer, Double> map_sq = new HashMap<>();

            try {
                FileReader fileReader = new FileReader(fileName);
                BufferedReader bufferedReader = new BufferedReader(fileReader);
                String line;
                while ((line = bufferedReader.readLine()) != null) {

                    String[] parts = line.split("\t");
                    if (parts.length < 3) {
                        //System.out.println("Invalid line: " + line);
                        continue;
                    }
                    int loop = Integer.parseInt(parts[0]);
                    int value = Integer.parseInt(parts[1]);
                    double p = Double.valueOf(parts[2]);
                    if (!map.containsKey(value)) {
                        map.put(value, 0d);
                        map_sq.put(value, 0d);
                    }

                    double oldValue = map.get(value);
                    double newValue = oldValue + p;
                    map.put(value, newValue);

                    double oldValue_sq = map_sq.get(value);
                    double newValue_sq = oldValue_sq + p * p;
                    map_sq.put(value, newValue_sq);

                }
            } catch (IOException e) {
                throw new RuntimeException(e);
            }

            var keys = map.keySet().stream().sorted().toArray(Integer[]::new);

            double[] mean_arr = new double[keys.length];
            double[] SE_arr = new double[keys.length];

            for (int i = 0; i < keys.length; i++) {
                int key = keys[i];
                double p = map.get(key);
                double p_sq = map_sq.get(key);
                double mean = p / 30;
                mean_arr[i] = mean;
                double variance = (p_sq - mean * mean * 30) / 29;

                double stddev = Math.sqrt(variance);
                double SE = stddev / Math.sqrt(30);

                //System.out.println(SE);
                SE_arr[i] = SE;
            }

            System.out.print("" + keys[0] + "\t");
            double ratio = mean_arr[1] / mean_arr[0];
            System.out.print("" + ratio + "\t");

            double seRatio = (1 / mean_arr[0]) * SE_arr[1] + (mean_arr[1] / (mean_arr[0] * mean_arr[0])) * SE_arr[0];
            System.out.print("" + seRatio);

            System.out.println();




//            double s0 = 0;
//            double s1 = 0;
//            for (int i: map.keySet()) {
//                if (results[i] > 0) {
//                    s0 += results[i];
//                    s1 += map.get(i);
//                }
//            }
//            double ratio = s1 / s0;
//
//            for (int i: map.keySet()) {
//                if (results[i] == 0) {
//                    results[i] = map.get(i) / ratio;
//                }
//            }
        }

//        for (int i=0; i<results.length; i++) {
//            System.out.println("" + i + "\t" + results[i]);
//        }
    }
}