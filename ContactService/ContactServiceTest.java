import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

public class ContactServiceTest {
    private ContactService service;
    private Contact contact;

    @BeforeEach
    void setUp() {
        service = new ContactService();
        contact = new Contact("ID123", "John", "Smith", "9125551234", "123 Main Street");
    }

    @Test
    void addsContactWithUniqueId() {
        service.addContact(contact);
        assertSame(contact, service.getContact("ID123"));
    }

    @Test
    void rejectsDuplicateIds() {
        service.addContact(contact);
        Contact duplicate = new Contact("ID123", "Jane", "Doe", "4045551234", "456 Oak Road");
        assertThrows(IllegalArgumentException.class, () -> service.addContact(duplicate));
        assertSame(contact, service.getContact("ID123"));
    }

    @Test
    void rejectsNullContact() {
        assertThrows(IllegalArgumentException.class, () -> service.addContact(null));
    }

    @Test
    void deletesContactById() {
        service.addContact(contact);
        service.deleteContact("ID123");
        assertNull(service.getContact("ID123"));
    }

    @Test
    void rejectsDeletionOfUnknownId() {
        assertThrows(IllegalArgumentException.class, () -> service.deleteContact("MISSING"));
    }

    @Test
    void updatesAllPermittedFieldsById() {
        service.addContact(contact);
        service.updateFirstName("ID123", "Jane");
        service.updateLastName("ID123", "Doe");
        service.updatePhone("ID123", "4045551234");
        service.updateAddress("ID123", "456 Oak Road");
        Contact updated = service.getContact("ID123");
        assertAll(
            () -> assertEquals("ID123", updated.getContactId()),
            () -> assertEquals("Jane", updated.getFirstName()),
            () -> assertEquals("Doe", updated.getLastName()),
            () -> assertEquals("4045551234", updated.getPhone()),
            () -> assertEquals("456 Oak Road", updated.getAddress())
        );
    }

    @Test
    void rejectsUpdatesToUnknownId() {
        assertAll(
            () -> assertThrows(IllegalArgumentException.class, () -> service.updateFirstName("MISSING", "Jane")),
            () -> assertThrows(IllegalArgumentException.class, () -> service.updateLastName("MISSING", "Doe")),
            () -> assertThrows(IllegalArgumentException.class, () -> service.updatePhone("MISSING", "4045551234")),
            () -> assertThrows(IllegalArgumentException.class, () -> service.updateAddress("MISSING", "456 Oak Road"))
        );
    }

    @Test
    void rejectsInvalidUpdateWithoutChangingStoredValue() {
        service.addContact(contact);
        assertThrows(IllegalArgumentException.class, () -> service.updatePhone("ID123", "bad"));
        assertEquals("9125551234", service.getContact("ID123").getPhone());
    }

    @Test
    void allowsReusingIdAfterDeletion() {
        service.addContact(contact);
        service.deleteContact("ID123");
        Contact replacement = new Contact("ID123", "Jane", "Doe", "4045551234", "456 Oak Road");
        service.addContact(replacement);
        assertSame(replacement, service.getContact("ID123"));
    }

    @Test
    void updatesAndDeletesOnlyRequestedContact() {
        service.addContact(contact);
        Contact other = new Contact("ID456", "Other", "Person", "0123456789", "Other address");
        service.addContact(other);
        service.updateFirstName("ID123", "Jane");
        service.updateLastName("ID123", "Doe");
        service.updatePhone("ID123", "4045551234");
        service.updateAddress("ID123", "New address");
        assertEquals("Other", other.getFirstName());
        assertEquals("Person", other.getLastName());
        assertEquals("0123456789", other.getPhone());
        assertEquals("Other address", other.getAddress());
        service.deleteContact("ID123");
        assertNull(service.getContact("ID123"));
        assertSame(other, service.getContact("ID456"));
    }

    @Test
    void rejectsInvalidTextUpdatesWithoutChangingContact() {
        service.addContact(contact);
        assertThrows(IllegalArgumentException.class, () -> service.updateFirstName("ID123", null));
        assertThrows(IllegalArgumentException.class, () -> service.updateLastName("ID123", "12345678901"));
        assertThrows(IllegalArgumentException.class, () -> service.updateAddress("ID123", null));
        assertEquals("John", contact.getFirstName());
        assertEquals("Smith", contact.getLastName());
        assertEquals("123 Main Street", contact.getAddress());
    }

}
