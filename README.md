​Device Maintenance Scheduler (CS212 – Data Structures)
​A menu-driven C++ console application developed for the CS212 – Data Structures course at Misr University for Science and Technology (College of Information Technology).  
​Data Structures Used
​Binary Search Tree (BST): Stores device records ordered by unique Asset ID; supports insertion, search, deletion, and Inorder / Preorder traversals.  
​Circular Queue: Fixed-size array queue (capacity = 100) storing devices with Waiting status in FIFO order.  
​Stack: Fixed-size array stack (capacity = 100) storing Completed device IDs in LIFO order and supporting Undo.  
​Singly Linked List: Stores maintenance plans (planId, assetId, details, next) and deletes plans linked to a deleted device.  
​Bubble Sort: Sorts devices in descending priority order (3 High to 1 Low) using parallel arrays.  
​Menu Options (1–16)
​1. Add New Device  
​2. Delete Device  
​3. Search Device  
​4. Display All Devices  
​5. Add Device to Maintenance Queue  
​6. View Waiting Devices  
​7. Process Next Device  
​8. View Completed Maintenance  
​9. Undo Last Completed Maintenance  
​10. Add Maintenance Plan  
​11. Delete Maintenance Plan  
​12. Search Maintenance Plan  
​13. Display All Maintenance Plans  
​14. Display Devices Sorted by Priority  
​15. Display BST Traversals  
​16. Exit  
​Repository Structure
​README.md: Project overview and instructions.  
​src/src.cpp: C++ source code.  
​report/report.docx: Project report.  
​Tests/: Test cases and sample inputs (to be added).  
​Screenshots/: Execution screenshots (to be added).  
​How to Compile and Run
cd src
g++ -std=c++17 src.cpp -o scheduler
./scheduler
Team Members
Seif Ahmed Abdulaziz Mohamad Ibrahim Sharaawy (200067648)  
Mostafa Montaser Mostafa El-Badrawy Hesballah (200067708)  
Amr Mohamed Ezzat Atya ElManzalawi (200069134)  
Omar Hany Mohamed Ashour AbdelRahman Al-Sharif (200081733)  
Kareem Ashraf Abdelfattah Mahmoud Mohamed Nofal (200084014)
