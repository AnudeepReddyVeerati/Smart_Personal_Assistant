# Smart Personal Assistant (SPA)

A comprehensive command-line personal productivity application written in C that helps you manage tasks, events, contacts, and reminders efficiently.

## Features

### 📋 Task Management
- **Priority-based Task Queue**: Add tasks with priority levels (1 = High, 3 = Low)
- **Task Tracking**: View all tasks with completion status
- **Mark Complete**: Mark multiple tasks as completed in one session
- **Smart Display**: Shows task priority and completion status with visual indicators

### 📅 Calendar & Event Management
- **Event Scheduling**: Add events with specific dates and times
- **Date-based Lookup**: View all events for any given date
- **Upcoming Events**: Display next 3 upcoming events within 30 days
- **Event Rescheduling**: Move events to different dates and times
- **Smart Reminders**: Automatic popup notifications for current time events

### 👥 Contact Management
- **Contact Storage**: Store name, phone, and email information
- **Binary Search Tree**: Efficiently organized contacts in alphabetical order
- **Search Functionality**: Find contacts by exact name or partial name matching
- **Case-insensitive Search**: Search works regardless of letter case
- **Complete Contact Listing**: View all contacts in alphabetical order

### ⏰ Reminder System
- **Real-time Monitoring**: Continuously checks for upcoming events
- **Cross-platform Notifications**: 
  - Windows: Native popup messages
  - Linux/Unix: Console notifications
- **Time-based Alerts**: Automatic reminders when events are due

## Technical Implementation

### Data Structures Used
- **Priority Queue**: Linked list implementation for task management
- **Hash Table**: Efficient event storage and retrieval by date
- **Binary Search Tree**: Optimized contact storage and searching
- **Dynamic Memory Management**: Efficient memory usage with malloc/free

### Key Algorithms
- **Hash Function**: Date-based hashing for O(1) event lookup
- **BST Operations**: Insert, search, and traversal for contacts
- **Date Arithmetic**: Calendar calculations for upcoming events
- **String Processing**: Robust input handling and validation

## Installation & Setup

### Prerequisites
- GCC compiler or any C compiler
- Standard C library support
- Windows SDK (for Windows popup notifications)

### Compilation

```bash
# Linux/Unix/macOS
gcc -o spa spa.c

# Windows
gcc -o spa.exe spa.c -luser32

# Alternative with make (if you have a Makefile)
make spa
```

### Running the Application
```bash
# Linux/Unix/macOS
./spa

# Windows
spa.exe
```

## Usage Guide

### Getting Started
1. Run the application
2. Enter your name when prompted
3. The system will greet you based on the current time of day
4. Use the numbered menu to navigate through features

### Menu Options
1. **Add Task** - Create a new task with priority
2. **View Tasks** - Display all tasks with status
3. **Mark Tasks as Completed** - Update task completion status
4. **Add Event** - Schedule a new event
5. **View Events for a Date** - See all events on a specific date
6. **View Upcoming Events** - Display next few upcoming events
7. **Reschedule Event** - Move an event to a different date/time
8. **Add Contact** - Store new contact information
9. **View All Contacts** - List all contacts alphabetically
10. **Search Contact** - Find contacts by name (partial matching supported)
11. **Exit** - Close the application

### Date Format
- Use `YYYY-MM-DD` format for dates (e.g., 2024-03-15)
- Use `HH:MM` format for times (e.g., 14:30)

### Priority Levels
- **1** = High Priority
- **2** = Medium Priority  
- **3** = Low Priority

## Example Usage

```
Enter the User name: John Doe

Good morning, John Doe!
Welcome to Smart Personal Assistant (SPA)!

Menu:
1. Add Task
...
Enter your choice: 1
Enter task description: Complete project documentation
Enter priority (1 = High, 3 = Low): 1

Menu:
1. Add Task
...
Enter your choice: 4
Enter date (YYYY-MM-DD): 2024-03-20
Enter time (HH:MM): 15:30
Enter event description: Team meeting
```

## File Structure

```
spa.c           # Main source code
README.md       # This documentation
Makefile        # Build configuration (optional)
```

## System Requirements

- **Memory**: Minimal RAM usage through efficient data structures
- **Storage**: No persistent storage required (data exists during session)
- **OS Compatibility**: 
  - Windows (with popup notifications)
  - Linux/Unix (console notifications)
  - macOS (console notifications)

## Limitations

- **Session-based**: Data is not persisted between sessions
- **Single User**: Designed for individual use
- **Memory Constraints**: Limited by available system memory
- **No Network Features**: Operates locally only

## Future Enhancements

- [ ] File-based data persistence
- [ ] Multi-user support
- [ ] Network synchronization
- [ ] Advanced recurring events
- [ ] Email integration for reminders
- [ ] GUI interface option
- [ ] Import/Export functionality
- [ ] Advanced search filters

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/new-feature`)
3. Commit your changes (`git commit -am 'Add new feature'`)
4. Push to the branch (`git push origin feature/new-feature`)
5. Create a Pull Request

## License

This project is open source and available under the [MIT License](LICENSE).

## Author

Created as a demonstration of data structures and algorithms implementation in C.

## Support

For questions, suggestions, or bug reports, please open an issue in the GitHub repository.

---

**Note**: This application demonstrates practical implementation of fundamental computer science concepts including data structures (linked lists, hash tables, binary trees), algorithms (searching, sorting), and system programming in C.