import io.github.conao3.leanfran.test.depth.Api;
import java.math.BigInteger;

public final class DepthCheck {
    public static void main(String[] args) {
        var n = new BigInteger(args[1]);
        var answer = switch (args[0]) {
            case "self" -> Api.self(n);
            case "mutual" -> Api.mutualCount(n);
            case "cps" -> Api.cps(n);
            case "chain" -> Api.chain(n);
            default -> throw new IllegalArgumentException(args[0]);
        };
        System.out.println(answer);
    }
}
