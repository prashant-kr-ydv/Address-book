# Address Book Management System

A terminal-based address book written in C. Manage up to 100 contacts and find someone using just part of their name or phone number. Each record stores a name, a phone number, and an email address.

## Build and run

On Linux with GCC and glibc, run these commands from the directory containing `main.c`, `contact.c`, and `contact.h`.

```sh
gcc -D_GNU_SOURCE -std=c11 main.c contact.c -o address_book
./address_book
```

The build enables GNU extensions so glibc declares `strcasestr()` for case-insensitive name searches. Other platforms may need replacements for `strcasestr()` and `strcasecmp()`.

On the first run, `No existing contact file found.` is expected. Choose **6. Exit** to save your contacts before closing the terminal.

## Menu

| Choice | Action | How it works |
| --- | --- | --- |
| 1 | Create | Enter a name, a 10-digit phone number, and an email address. The program checks for duplicates and validates the fields. |
| 2 | Search | Enter part of a name, a sequence of phone digits, or an exact email address. |
| 3 | Edit | Find a contact by name and update the name, phone number, or email. |
| 4 | Delete | Enter the full name to remove the first matching contact. Capitalization is ignored. |
| 5 | List | Display all contacts in a numbered table. |
| 6 | Exit | Write the current list to `contacts.txt` and quit. |

## Try it

1. Choose **1** and enter `Asha Rao`, `9876543210`, and `asha@example.com` at the prompts.
2. Choose **2** and search by name for `ash`. The search matches `Asha Rao` regardless of capitalization. Searching by phone for `4321` also finds this record.
3. Choose **6**, restart with `./address_book`, and choose **5** to see the saved contact.

## How the data is stored

`main.c` runs the menu. `contact.h` defines the `Contact` and `AddressBook` structures and the `MAX_CONTACTS` limit. `contact.c` handles validation, searches, updates, and file operations.

The program loads `contacts.txt` from the current working directory at startup. It keeps records in an array and tracks the number of entries with `contactCount`. Deleting a record shifts later entries one position to the left.

On exit, the program rewrites the file with one comma-separated record per line, without a header.

```text
Asha Rao,9876543210,asha@example.com
```

**Privacy tip** — Contacts are stored in plain text. Keep personal data out of public repositories by adding these entries to `.gitignore` before your first commit.

```gitignore
contacts.txt
address_book
*.out
*.pch
```

## Current limitations

- Changes are saved only through the Exit option. Closing the terminal early can discard edits.
- The address book has a fixed capacity of 100 contacts.
- Enter numbers at menu prompts. Letters can cause the menu to repeat because the program does not consistently handle failed numeric input.
