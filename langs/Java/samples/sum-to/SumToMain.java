import java.math.BigInteger;
import sample.sumto.Arithmetic;

public final class SumToMain {
    public static void main(String[] args) {
        System.out.println(Arithmetic.sumTo(new BigInteger(args[0]), BigInteger.ZERO));
    }
}
