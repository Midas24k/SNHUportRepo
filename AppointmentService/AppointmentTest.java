import static org.junit.jupiter.api.Assertions.*;
import java.util.Date;
import java.lang.reflect.Modifier;
import org.junit.jupiter.api.Test;

class AppointmentTest {
    private Date future() { return new Date(System.currentTimeMillis() + 86400000L); }

    @Test void validAppointment() {
        Date date = future();
        Appointment appointment = new Appointment("A1", date, "Checkup");
        assertEquals("A1", appointment.getAppointmentId());
        assertEquals(date, appointment.getAppointmentDate());
        assertEquals("Checkup", appointment.getDescription());
    }
    @Test void maximumLengthsAccepted() {
        String description = "1234567890".repeat(5);
        Appointment appointment = new Appointment("1234567890", future(), description);
        assertEquals("1234567890", appointment.getAppointmentId());
        assertEquals(description, appointment.getDescription());
    }
    @Test void nullIdRejected() {
        assertThrows(IllegalArgumentException.class, () -> new Appointment(null, future(), "Checkup"));
    }
    @Test void longIdRejected() {
        assertThrows(IllegalArgumentException.class, () -> new Appointment("12345678901", future(), "Checkup"));
    }
    @Test void idIsImmutable() throws NoSuchFieldException {
        assertTrue(Modifier.isFinal(Appointment.class.getDeclaredField("appointmentId").getModifiers()));
        assertThrows(NoSuchMethodException.class, () -> Appointment.class.getMethod("setAppointmentId", String.class));
    }
    @Test void nullDateRejected() {
        assertThrows(IllegalArgumentException.class, () -> new Appointment("A1", null, "Checkup"));
    }
    @Test void pastDateRejected() {
        Date past = new Date(System.currentTimeMillis() - 86400000L);
        assertThrows(IllegalArgumentException.class, () -> new Appointment("A1", past, "Checkup"));
    }
    @Test void nullDescriptionRejected() {
        assertThrows(IllegalArgumentException.class, () -> new Appointment("A1", future(), null));
    }
    @Test void longDescriptionRejected() {
        assertThrows(IllegalArgumentException.class, () -> new Appointment("A1", future(), "x".repeat(51)));
    }
    @Test void inputDateCannotMutateAppointment() {
        Date date = future();
        long expected = date.getTime();
        Appointment appointment = new Appointment("A1", date, "Checkup");
        date.setTime(0);
        assertEquals(expected, appointment.getAppointmentDate().getTime());
    }
    @Test void returnedDateCannotMutateAppointment() {
        Appointment appointment = new Appointment("A1", future(), "Checkup");
        long expected = appointment.getAppointmentDate().getTime();
        appointment.getAppointmentDate().setTime(0);
        assertEquals(expected, appointment.getAppointmentDate().getTime());
    }
}
