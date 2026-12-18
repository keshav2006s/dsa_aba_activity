# How to Publish this Repository on GitHub (Windows Command Prompt)

## 1. Install Git (one time)
Download from https://git-scm.com/download/win and install with the default options. Open a **new** Command Prompt and check:
```
git --version
```

## 2. Tell Git who you are (one time)
```
git config --global user.name "Your Name"
git config --global user.email "your-github-email@example.com"
```

## 3. Create an empty public repository on GitHub
1. Log in to github.com and click **+ → New repository**.
2. Repository name: `DSA_ABA_Problem_Solving`
3. Select **Public**.
4. Leave *Add a README*, *.gitignore* and *license* **unchecked**.
5. Click **Create repository**.

## 4. Push the project
Open Command Prompt **inside this project folder** (in File Explorer click the address bar, type `cmd`, press Enter) and run, one line at a time:
```
git init
git add .
git commit -m "Add 14 data structure problems with tests"
git branch -M main
git remote add origin https://github.com/<your-username>/DSA_ABA_Problem_Solving.git
git push -u origin main
```
A browser window asks you to sign in to GitHub the first time. If the terminal asks for a password, paste a *personal access token* (GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic), tick **repo**), not your account password.

## 5. Check
Open `https://github.com/<your-username>/DSA_ABA_Problem_Solving` and confirm the 7 topic folders and `README.md` are visible.

## 6. Add the other group members (optional)
Repository → **Settings → Collaborators → Add people**.

## 7. Submit
Copy the repository URL, put it in the report, and submit the report PDF and the repository link on Google Classroom.

## Updating later
```
git add .
git commit -m "Describe your change"
git push
```

## Common errors
| Error | Fix |
|---|---|
| `'git' is not recognized` | Close and reopen Command Prompt after installing Git |
| `remote origin already exists` | `git remote set-url origin <repository-url>` |
| `rejected ... fetch first` | The repository was not empty: `git pull origin main --allow-unrelated-histories`, then `git push -u origin main` |
| `Authentication failed` | Use a personal access token instead of your password |
