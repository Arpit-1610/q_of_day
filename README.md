# Question of the Day

A daily coding challenge repository where a new problem is posted every day, and contributors submit their solutions in any programming language of their choice.

---

## Repository Structure

```text
.
├── DD-MM-YYYY/
│   ├── q.md
│   ├── Arpit_Aggarwal/
│   │   └── solution.py
│   └── Daiwik/
│       └── Main.java
└── README.md
```

- **`DD-MM-YYYY/`**: Folder representing the date of the challenge (e.g., `12-12-2026`).
- **`q.md`**: Contains the problem statement, constraints, and sample test cases for that day.
- **`[Name_of_submitter]/`**: Personal folder created by each participant inside the respective date directory to store their solution file(s).

---

## How to Participate

1. **Fork & Clone the Repository**
   Fork this repository to your GitHub account, then clone it locally:
   ```bash
   git clone https://github.com/<your-username>/<repo-name>.git
   cd <repo-name>
   ```

2. **Read Today's Question**
   Navigate to the current date's folder (`DD-MM-YYYY/`) and open `q.md` to read the problem statement.

3. **Create Your Solution Folder**
   Inside the `DD-MM-YYYY` directory, create a folder with your name or GitHub username:
   ```bash
   mkdir -p DD-MM-YYYY/Your_Name
   ```

4. **Add Your Solution**
   Write your code in any programming language of your choice and save your file(s) inside `DD-MM-YYYY/Your_Name/`.

5. **Commit & Push**
   Stage, commit, and push your changes to your forked repository:
   ```bash
   git add .
   git commit -m "Add solution for DD-MM-YYYY by Your_Name"
   git push origin main
   ```

6. **Open a Pull Request**
   Go to the original repository on GitHub and open a Pull Request from your fork with your solution.

---

## Submission Guidelines

- **Do not modify `q.md`** or any other participant's folder.
- **Stay consistent:** Use the same folder name (`Your_Name` or your GitHub handle) across different days so your submissions are easy to track.
- **Document your code:** Include brief comments explaining your approach, along with time and space complexity if possible.
- **Test before submitting:** Make sure your code compiles and runs cleanly against the sample test cases provided in `q.txt`.
