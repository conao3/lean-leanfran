import io.github.conao3.leanfran.Model;
import io.github.conao3.leanfran.cli.ModelTester;
import java.lang.reflect.Method;
import java.util.Map;

public class ModelTesterCheck {
    private static int attempts;
    private static int accepted;
    private static int limit;

    public static boolean accept() {
        return ++attempts == 1 || attempts > limit + 1;
    }

    public static int one() {
        return 1;
    }

    @Model(requires = "accept", refines = "one")
    public static int host() {
        accepted++;
        return 1;
    }

    @SuppressWarnings("unchecked")
    public static void main(String[] args) throws ReflectiveOperationException {
        var tester = new ModelTester();
        var field = ModelTester.class.getDeclaredField("specs");
        field.setAccessible(true);
        var specs = (Map<String, Method>) field.get(tester);
        specs.put("accept", ModelTesterCheck.class.getMethod("accept"));
        specs.put("one", ModelTesterCheck.class.getMethod("one"));
        var test = ModelTester.class.getDeclaredMethod("test", String.class, Method.class);
        test.setAccessible(true);
        for (limit = 200; limit <= 201; limit++) {
            attempts = accepted = 0;
            boolean passed = (boolean) test.invoke(tester, "host", ModelTesterCheck.class.getMethod("host"));
            if (passed != (limit == 200) || attempts != 202 || accepted != (passed ? 2 : 1)) {
                throw new AssertionError("incorrect discard limit");
            }
        }
    }
}
