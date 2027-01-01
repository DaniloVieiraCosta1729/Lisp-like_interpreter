# Lisp-like interpreter

## What is it?
As the title says, it is an interpreter for a lisp-like programming language that was designed by Daniel Holder. The language will not be exactly the same as Daniel's since I will implement my own ideas into this language. 
The way the language will be running may differ too. Since I saw an implementation of a minimal virtual machine by Tsoding, (and made my own variation of it), I've been looking for an opportunity to make a VM. I don't know how Daniel will make this interpreter yet, but I may use a VM and a server to run the language (e.g., a local server responding to my apps via unix domain sockets; blocking when it has no request; and using the VM to run the "lisp" expression requested).

## Goals
My goal is to finally learn how to make parsers, ASTs, etc., and integrate this knowledge into my projects, where I would love to have an REPL running a VM that interprets a language created by me.
For some reason, I always stop my projects when I have to make some parser; so I hope this will fix it.

`book: https://www.buildyourownlisp.com/contents`
