/** javac does not know that the interface is sealed, because the class file for Java 11 cannot say it. */
public final class FakeTree implements boundary.Boundaries.Tree {
    @Override
    public String toJson() {
        return "{}";
    }
}
