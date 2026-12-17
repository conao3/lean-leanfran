import io.github.conao3.leanfran.test.vectors.Api;
import io.github.conao3.leanfran.LeanBytes;
import java.math.BigInteger;
import java.util.ArrayList;
import java.util.concurrent.CyclicBarrier;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;
import java.util.concurrent.TimeUnit;

public final class DifferentialCheck {
    private static final int THREADS = 8;
    private static final int ROUNDS = 256;

    public static void main(String[] args) throws Exception {
        var barrier = new CyclicBarrier(THREADS);
        // Race the first facade use as well as the updates to shared constants.
        try (var pool = Executors.newFixedThreadPool(THREADS)) {
            var results = new ArrayList<Future<String>>();
            for (int thread = 0; thread < THREADS; thread++) {
                final int id = thread;
                results.add(pool.submit(() -> {
                    barrier.await(30, TimeUnit.SECONDS);
                    var out = new StringBuilder();
                    for (int round = 0; round < ROUNDS; round++) {
                        out.append(Api.render("thread-" + id + "-round-" + round)).append('\n');
                    }
                    return out.toString();
                }));
            }
            for (var result : results) {
                System.out.print(result.get(30, TimeUnit.SECONDS));
            }
        }
        System.out.println(Api.probe(BigInteger.ZERO));
        byte[] bytes = new byte[256];
        for (int i = 0; i < bytes.length; i++) bytes[i] = (byte) i;
        Api.byteProbe(LeanBytes.copyOf(bytes));
    }
}
