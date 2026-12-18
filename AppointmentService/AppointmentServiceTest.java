import static org.junit.jupiter.api.Assertions.*;
import java.util.Date;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

class AppointmentServiceTest {
    private AppointmentService service;
    @BeforeEach void setUp() { service = new AppointmentService(); }
    private Appointment appointment(String id) {
        return new Appointment(id, new Date(System.currentTimeMillis() + 86400000L), "Checkup");
    }
    @Test void addUniqueAppointments() {
        Appointment first = appointment("A1"), second = appointment("A2");
        service.addAppointment(first);
        service.addAppointment(second);
        assertSame(first, service.getAppointment("A1"));
        assertSame(second, service.getAppointment("A2"));
    }
    @Test void duplicateIdRejectedWithoutReplacingOriginal() {
        Appointment original = appointment("A1");
        service.addAppointment(original);
        assertThrows(IllegalArgumentException.class, () -> service.addAppointment(appointment("A1")));
        assertSame(original, service.getAppointment("A1"));
    }
    @Test void nullAppointmentRejected() {
        assertThrows(IllegalArgumentException.class, () -> service.addAppointment(null));
    }
    @Test void deleteOnlyRequestedAppointment() {
        service.addAppointment(appointment("A1"));
        Appointment second = appointment("A2");
        service.addAppointment(second);
        service.deleteAppointment("A1");
        assertNull(service.getAppointment("A1"));
        assertSame(second, service.getAppointment("A2"));
    }
    @Test void deleteUnknownIdRejected() {
        assertThrows(IllegalArgumentException.class, () -> service.deleteAppointment("missing"));
    }
    @Test void deletedIdCanBeReused() {
        service.addAppointment(appointment("A1"));
        service.deleteAppointment("A1");
        Appointment replacement = appointment("A1");
        service.addAppointment(replacement);
        assertSame(replacement, service.getAppointment("A1"));
    }
}
