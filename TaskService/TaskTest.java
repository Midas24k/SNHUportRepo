import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.Test;

class TaskTest {
    @Test
    void createsValidTaskAndPreservesId() {
        Task task = new Task("1234567890", "N".repeat(20), "D".repeat(50));
        assertEquals("1234567890", task.getTaskId());
        assertEquals(20, task.getName().length());
        assertEquals(50, task.getDescription().length());
        assertTrue(java.lang.reflect.Modifier.isFinal(
            java.util.Arrays.stream(Task.class.getDeclaredFields())
                .filter(f -> f.getName().equals("taskId")).findFirst().orElseThrow().getModifiers()));
        assertFalse(java.util.Arrays.stream(Task.class.getMethods())
            .anyMatch(m -> m.getName().equals("setTaskId")));
    }

    @Test
    void rejectsInvalidIds() {
        assertThrows(IllegalArgumentException.class, () -> new Task(null, "Name", "Description"));
        assertThrows(IllegalArgumentException.class, () -> new Task("12345678901", "Name", "Description"));
    }

    @Test
    void rejectsInvalidNames() {
        assertThrows(IllegalArgumentException.class, () -> new Task("1", null, "Description"));
        assertThrows(IllegalArgumentException.class, () -> new Task("1", "N".repeat(21), "Description"));
    }

    @Test
    void rejectsInvalidDescriptions() {
        assertThrows(IllegalArgumentException.class, () -> new Task("1", "Name", null));
        assertThrows(IllegalArgumentException.class, () -> new Task("1", "Name", "D".repeat(51)));
    }

    @Test
    void updatesAllowedFieldsAndRejectsInvalidUpdates() {
        Task task = new Task("1", "Original", "Original description");
        task.setName("Updated");
        task.setDescription("Updated description");
        assertEquals("Updated", task.getName());
        assertEquals("Updated description", task.getDescription());
        assertThrows(IllegalArgumentException.class, () -> task.setName(null));
        assertThrows(IllegalArgumentException.class, () -> task.setName("N".repeat(21)));
        assertThrows(IllegalArgumentException.class, () -> task.setDescription(null));
        assertThrows(IllegalArgumentException.class, () -> task.setDescription("D".repeat(51)));
        assertEquals("Updated", task.getName());
        assertEquals("Updated description", task.getDescription());
    }
}
