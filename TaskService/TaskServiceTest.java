import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

class TaskServiceTest {
    private TaskService service;

    @BeforeEach
    void setUp() {
        service = new TaskService();
        service.addTask(new Task("1", "First", "First description"));
    }

    @Test
    void addsUniqueTasks() {
        service.addTask(new Task("2", "Second", "Second description"));
        assertEquals("Second", service.getTask("2").getName());
        assertThrows(IllegalArgumentException.class,
            () -> service.addTask(new Task("1", "Duplicate", "Duplicate description")));
        assertThrows(IllegalArgumentException.class, () -> service.addTask(null));
        assertEquals("First", service.getTask("1").getName());
    }

    @Test
    void deletesById() {
        service.deleteTask("1");
        assertNull(service.getTask("1"));
        assertThrows(IllegalArgumentException.class, () -> service.deleteTask("1"));
    }

    @Test
    void updatesNameById() {
        service.updateTaskName("1", "Updated name");
        assertEquals("Updated name", service.getTask("1").getName());
        assertThrows(IllegalArgumentException.class, () -> service.updateTaskName("1", null));
        assertThrows(IllegalArgumentException.class, () -> service.updateTaskName("missing", "Name"));
    }

    @Test
    void updatesDescriptionById() {
        service.updateTaskDescription("1", "Updated description");
        assertEquals("Updated description", service.getTask("1").getDescription());
        assertThrows(IllegalArgumentException.class, () -> service.updateTaskDescription("1", "D".repeat(51)));
        assertThrows(IllegalArgumentException.class, () -> service.updateTaskDescription("missing", "Description"));
    }

    @Test
    void updatesAndDeletesOnlyRequestedTask() {
        Task other = new Task("2", "Second", "Second description");
        service.addTask(other);
        service.updateTaskName("1", "Updated");
        service.updateTaskDescription("1", "Updated description");
        assertEquals("1", service.getTask("1").getTaskId());
        assertEquals("Second", other.getName());
        assertEquals("Second description", other.getDescription());
        service.deleteTask("1");
        assertNull(service.getTask("1"));
        assertSame(other, service.getTask("2"));
    }

}
