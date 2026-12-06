# Tiny AI agent demo for my semester project (AI Agents)
# Tahamid Motin
#
# The point of this is to show the agent loop:
#   look at the goal -> pick a tool -> run it -> look at the result -> repeat
# until the agent decides it's done.
#
# The "brain" here is just if-statements so it runs offline with no API key.
# In a real agent you'd swap pick_next_step() for a call to an LLM
# (ChatGPT, Claude, Gemini, etc.) and the rest of the loop stays the same.

import csv
import sys

GRADES_FILE = "grades.csv"
TODO_FILE = "todo.txt"
MAX_STEPS = 6   # safety limit so it can't loop forever


# ---------- tools ----------
# each tool is a normal function. the agent can only affect the world through these.

def read_grades(category):
    """returns a list of percentages for assignments that start with category (ex: 'Quiz')"""
    percents = []
    with open(GRADES_FILE) as f:
        for row in csv.DictReader(f):
            if row["assignment"].lower().startswith(category.lower()):
                percents.append(float(row["score"]) / float(row["out_of"]) * 100)
    return percents


def calculator(numbers):
    """just averages a list of numbers"""
    if len(numbers) == 0:
        return 0
    return round(sum(numbers) / len(numbers), 1)


def add_todo(task):
    with open(TODO_FILE, "a") as f:
        f.write("- " + task + "\n")
    return "added: " + task


TOOLS = {
    "read_grades": read_grades,
    "calculator": calculator,
    "add_todo": add_todo,
}


# ---------- the "brain" ----------

def pick_next_step(goal, memory):
    """
    looks at the goal + what happened so far and decides what to do next.
    returns (tool_name, tool_input, reason) or ("done", final_answer, reason)
    """
    goal = goal.lower()

    # figure out which category the user cares about
    category = "Quiz"
    if "lab" in goal:
        category = "Lab"

    if "average" in goal and "grades" not in memory:
        return "read_grades", category, "I need the " + category.lower() + " scores before I can average anything"

    if "average" in goal and "average" not in memory:
        return "calculator", memory["grades"], "I have the scores, now I'll average them"

    # if the average is low, the agent decides on its own to plan some studying
    wants_todo = "todo" in goal or "plan" in goal
    if wants_todo and "todo" not in memory:
        if memory.get("average", 100) < 85:
            task = "Review " + category.lower() + " material (average is " + str(memory["average"]) + "%)"
        else:
            task = "Quick review of " + category.lower() + "s, doing fine"
        return "add_todo", task, "the user wanted a plan so I'll put it on the to-do list"

    # nothing left to do
    answer = "Your " + category.lower() + " average is " + str(memory.get("average")) + "%."
    if "todo" in memory:
        answer += " I added \"" + memory["todo"] + "\" to your to-do list."
    return "done", answer, "I have everything the goal asked for"


# ---------- the agent loop ----------

def run_agent(goal):
    print("GOAL:", goal)
    print()
    memory = {}   # what the agent has learned so far

    for step in range(1, MAX_STEPS + 1):
        tool_name, tool_input, reason = pick_next_step(goal, memory)

        print("Step", step)
        print("  thinking:", reason)

        if tool_name == "done":
            print()
            print("ANSWER:", tool_input)
            return tool_input

        print("  action:  ", tool_name, "(", tool_input, ")")
        result = TOOLS[tool_name](tool_input)
        print("  result:  ", result)
        print()

        # save the result so the brain can see it next time around
        if tool_name == "read_grades":
            memory["grades"] = result
        elif tool_name == "calculator":
            memory["average"] = result
        elif tool_name == "add_todo":
            memory["todo"] = tool_input

    print("hit the step limit, stopping")


if __name__ == "__main__":
    if len(sys.argv) > 1:
        user_goal = " ".join(sys.argv[1:])
    else:
        user_goal = "What's my quiz average? If it's bad, plan some studying on my todo list."
    run_agent(user_goal)
