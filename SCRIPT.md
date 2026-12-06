# Video Script: AI Agents (about 6 minutes)

Talking speed is around 140 words per minute, so this lands close to 6:00. Times are rough, don't stress if you're off by a few seconds.

---

## Slide 1: Title (0:00 - 0:20)

Hi everyone, my name is Tahamid Motin, and for my semester project I'm talking about AI agents. Basically, what happens when AI stops just answering questions and actually starts doing things for you.

## Slide 2: Chatbot vs. Agent (0:20 - 1:00)

So most of us have used a chatbot. You ask it something, it gives you an answer, and that's it. If you want something done, you still have to go do it yourself.

An AI agent is different. You give it a goal instead of a question. Something like "find my lowest grade and plan when I should study for it." The agent figures out the steps, uses tools to actually do them, checks the results, and keeps going until the goal is done.

The easiest way I think about it: a chatbot tells you how to do something, an agent does it.

## Slide 3: What an Agent Is Made Of (1:00 - 1:50)

Pretty much every agent has the same four parts.

First, the brain. Usually this is a large language model, like the ones behind ChatGPT, Claude, or Gemini. It's what reads the goal and decides what to do next.

Second, tools. These are things the agent is allowed to use: searching the web, running code, reading files, sending an email. Without tools the model can only talk.

Third, memory. The agent has to remember what it already tried and what happened, otherwise it would keep repeating the same step.

And fourth, the loop, which is the part that actually makes it an agent.

## Slide 4: The Agent Loop (1:50 - 2:30)

The loop goes like this. The agent looks at the goal and what it knows so far. It thinks about what to do next. It takes an action by calling a tool. Then it looks at the result. And then it goes back to the start.

It repeats that until it decides the goal is finished, or until it hits a limit. This pattern is sometimes called ReAct, short for reasoning and acting, because the model switches back and forth between thinking and doing.

## Slide 5: Where Agents Show Up Today (2:30 - 3:15)

You can already see agents in a lot of places.

Coding agents can read a whole codebase, make changes, run the tests, and fix their own mistakes. Browser and computer agents can click through websites and fill out forms. Research agents can search dozens of sources and write up a report. And companies use them for customer support, where the agent can actually look up your order and process a return instead of just pointing you to a help page.

The common thread is that all of these take multiple steps on their own.

## Slide 6: My Demo (3:15 - 4:30)

To show how the loop works, I wrote a small agent in Python. It's in my GitHub repo.

[switch to terminal / show the code]

The agent has three tools: one that reads my grades from a CSV file, a calculator, and one that adds tasks to a to-do list. To keep it simple and runnable without an API key, the "brain" is just some if-statements instead of a real language model. But the loop is the same loop a real agent uses.

[run: python agent.py]

So I give it the goal "What's my quiz average? If it's bad, plan some studying." Step one, it realizes it needs the scores, so it calls the read grades tool. Step two, it averages them and gets 82.5 percent. Step three, since that's under 85, it decides by itself to add a study task to my to-do list. And step four, it sees it has everything it needs and gives me the final answer.

If I ask about labs instead, the average is higher, so it makes a different decision. Same loop, different path. In a real agent, you'd just swap my if-statements for a call to an LLM.

## Slide 7: The Problems (4:30 - 5:15)

Agents are powerful, but there are real problems.

One, mistakes add up. If the agent gets step two wrong, every step after that is built on a bad result.

Two, security. If an agent reads a web page or an email that has hidden instructions in it, it might follow them. That's called prompt injection, and it's one of the biggest open problems right now.

Three, cost and speed. Every step is another call to the model, so long tasks can get slow and expensive.

That's why good agents have limits, ask the user before doing anything risky like spending money or deleting files, and keep a human in the loop.

## Slide 8: What's Next (5:15 - 5:40)

Going forward, a few things are happening. Multi-agent systems, where several agents split up a big task and check each other's work. Standards for connecting agents to tools, like the Model Context Protocol, so any agent can plug into any app. And more agents running in the background on long tasks while you do something else.

## Slide 9: Wrap Up (5:40 - 6:00)

So to sum it up: an agent is an AI with a goal, tools, memory, and a loop. It can take real actions, which makes it really useful, but also means we have to be careful with it.

My code and slides are on my GitHub, link is in the description. Thanks for watching, and I'm looking forward to your comments.
