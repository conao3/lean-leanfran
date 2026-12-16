import java.math.BigInteger;
import java.util.List;
import sample.pricing.Discount;
import sample.pricing.PricingApi;

public final class PricingMain {
    public static void main(String[] args) {
        var subtotal = new BigInteger(args[0]);
        var percent = new BigInteger(args[1]);
        var discount = new Discount.Percent(percent);
        System.out.println(PricingApi.total(List.of(subtotal), discount));
    }
}
