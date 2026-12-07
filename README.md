# AI Agents - Semester Project

**Student:** Tahamid Motin
**Topic:** AI Agents

## Video
YouTube: **[paste your link here after uploading]**

## What's in this repo
- `slides/` - the presentation slides (export from Canva as PowerPoint and put the file here)
- `SCRIPT.md` - the script I used for the 6 minute video
- `demo/agent.cpp` - a small AI agent I wrote in C++ to show how the agent loop works
- `demo/grades.csv` - sample grades the demo agent reads

## About the demo
The agent has three tools: one reads grades from a CSV, one is a calculator, and one adds tasks to a to-do list. You give it a goal and it loops: look at the goal, pick a tool, run it, look at the result, repeat until it's done.

The "brain" is just if-statements so it runs with no API key. In a real agent that part would be a call to a language model, and the loop would stay the same.

## How to run it
You need a C++ compiler (g++ or clang++). No other libraries.

```
cd demo
g++ -std=c++17 -o agent agent.cpp
./agent
```

Or give it your own goal:

```
./agent "average my lab grades and plan studying"
```

It writes any to-do items to `todo.txt` in the same folder.
