import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.Test;

public class ContactTest {
    private Contact validContact() {
        return new Contact("ID123", "John", "Smith", "9125551234", "123 Main Street");
    }

    @Test
    void createsContactWithValidFields() {
        Contact contact = validContact();
        assertAll(
            () -> assertEquals("ID123", contact.getContactId()),
            () -> assertEquals("John", contact.getFirstName()),
            () -> assertEquals("Smith", contact.getLastName()),
            () -> assertEquals("9125551234", contact.getPhone()),
            () -> assertEquals("123 Main Street", contact.getAddress())
        );
    }

    @Test
    void rejectsInvalidContactIds() {
        assertThrows(IllegalArgumentException.class,
            () -> new Contact(null, "John", "Smith", "9125551234", "123 Main Street"));
        assertThrows(IllegalArgumentException.class,
            () -> new Contact("12345678901", "John", "Smith", "9125551234", "123 Main Street"));
    }

    @Test
    void rejectsInvalidNames() {
        Contact contact = validContact();
        assertThrows(IllegalArgumentException.class, () -> contact.setFirstName(null));
        assertThrows(IllegalArgumentException.class, () -> contact.setFirstName("ElevenChars"));
        assertThrows(IllegalArgumentException.class, () -> contact.setLastName(null));
        assertThrows(IllegalArgumentException.class, () -> contact.setLastName("ElevenChars"));
        assertEquals("John", contact.getFirstName());
        assertEquals("Smith", contact.getLastName());
    }

    @Test
    void rejectsInvalidPhoneNumbers() {
        Contact contact = validContact();
        for (String invalid : new String[] {null, "123456789", "12345678901", "12345abc90", "123-456-789"}) {
            assertThrows(IllegalArgumentException.class, () -> contact.setPhone(invalid));
        }
        assertEquals("9125551234", contact.getPhone());
    }

    @Test
    void rejectsInvalidAddresses() {
        Contact contact = validContact();
        assertThrows(IllegalArgumentException.class, () -> contact.setAddress(null));
        assertThrows(IllegalArgumentException.class, () -> contact.setAddress("1234567890123456789012345678901"));
        assertEquals("123 Main Street", contact.getAddress());
    }

    @Test
    void acceptsMaximumAllowedLengths() {
        Contact contact = new Contact("1234567890", "1234567890", "1234567890",
            "0123456789", "123456789012345678901234567890");
        assertEquals(10, contact.getContactId().length());
        assertEquals(30, contact.getAddress().length());
        assertEquals("1234567890", contact.getFirstName());
        assertEquals("1234567890", contact.getLastName());
        assertEquals("0123456789", contact.getPhone());
    }

    @Test
    void updatesAllowedFieldsWithoutChangingId() {
        Contact contact = validContact();
        contact.setFirstName("Jane");
        contact.setLastName("Doe");
        contact.setPhone("4045551234");
        contact.setAddress("456 Oak Road");
        assertAll(
            () -> assertEquals("ID123", contact.getContactId()),
            () -> assertEquals("Jane", contact.getFirstName()),
            () -> assertEquals("Doe", contact.getLastName()),
            () -> assertEquals("4045551234", contact.getPhone()),
            () -> assertEquals("456 Oak Road", contact.getAddress())
        );
    }

    @Test
    void idIsImmutable() throws NoSuchFieldException {
        assertTrue(java.lang.reflect.Modifier.isFinal(Contact.class.getDeclaredField("contactId").getModifiers()));
        assertThrows(NoSuchMethodException.class, () -> Contact.class.getMethod("setContactId", String.class));
    }

    @Test
    void constructorRejectsInvalidFields() {
        for (String invalid : new String[] {null, "12345678901"}) {
            assertThrows(IllegalArgumentException.class, () -> new Contact("ID", invalid, "Smith", "0123456789", "Address"));
            assertThrows(IllegalArgumentException.class, () -> new Contact("ID", "John", invalid, "0123456789", "Address"));
        }
        for (String invalid : new String[] {null, "123456789", "12345678901", "12345abc90"}) {
            assertThrows(IllegalArgumentException.class, () -> new Contact("ID", "John", "Smith", invalid, "Address"));
        }
        for (String invalid : new String[] {null, "1234567890123456789012345678901"}) {
            assertThrows(IllegalArgumentException.class, () -> new Contact("ID", "John", "Smith", "0123456789", invalid));
        }
    }

}
