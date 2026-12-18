public class Task {
    private final String taskId;
    private String name;
    private String description;

    public Task(String taskId, String name, String description) {
        validate(taskId, 10, "Task ID");
        validate(name, 20, "Name");
        validate(description, 50, "Description");
        this.taskId = taskId;
        this.name = name;
        this.description = description;
    }

    private static void validate(String value, int maxLength, String field) {
        if (value == null || value.length() > maxLength) {
            throw new IllegalArgumentException(field + " must not be null or exceed " + maxLength + " characters");
        }
    }

    public String getTaskId() { return taskId; }
    public String getName() { return name; }
    public String getDescription() { return description; }

    public void setName(String name) {
        validate(name, 20, "Name");
        this.name = name;
    }

    public void setDescription(String description) {
        validate(description, 50, "Description");
        this.description = description;
    }
}
