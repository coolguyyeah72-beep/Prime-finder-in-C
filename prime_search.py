import tkinter as tk
from tkinter.filedialog import askopenfilename


thefile=""


def newfile(event=None):
    global thefile
    thefile=askopenfilename(filetypes=(('A lot of prime numbers', '*.primebin'),('All files', '*.*')))
    if not thefile:
        file_lbl.config(text="No file selected")
        maxnum_disp.config(text="")
        title.config(text="open a file in the bottom right")
        return None
    file_lbl.config(text=f"file {thefile} is open.")
    title.config(text="check below for prime numbers")
    prime_it_be.config(text="",bg=defaultbg)
    with open(thefile,"rb") as number:
        number.seek(-8,2)
        maximum=int.from_bytes(number.read(8),byteorder="little",signed=True)
        maxnum_disp.config(text=f"{maximum}")


def readit(event=None):
    if not thefile:
        prime_it_be.config(text="open a file >>>>",bg='#f00')
        
        return
    try:
        text = entry.get()
        if text:
            #entry.delete(0,tk.END)
            if text.isdigit():
                bit=int(text)
            else:
                prime_it_be.config(text="Please fix your input")
                return

            
        else:
            return
        if bit<3:
            prime_it_be.config(text="i aint telling you")
            return "idk"
        if bit%2==0:
            prime_it_be.config(text="Composite!")
            return False
        with open(thefile,"rb") as primes:#type: ignore
            primes.seek(-8,2)
            maxnum=int.from_bytes(primes.read(8),byteorder="little",signed=True)
            print(maxnum)
            if bit>maxnum:
                prime_it_be.config(text="Too big!")
                return "idk its too big"
            bytetarget,bitPow=divmod(((bit-3)//2),8)
            primes.seek(bytetarget)
            poopy=primes.read(1)
            mask=2**bitPow
            isit=int.from_bytes(poopy,byteorder="little")&mask
            if not(isit):
                prime_it_be.config(text="Prime!")
                return False
            else:
                prime_it_be.config(text="Composite!")
                return True
    except:
        pass

root=tk.Tk()
root.title("Prime finder 9,000")
root.resizable(False, False) 

defaultbg = root.cget('bg')

root.columnconfigure(0,weight=1)
root.rowconfigure(0,weight=1)

frame = tk.Frame(root)
frame.grid(row=0,column=0,sticky="nsew")
frame.columnconfigure(0,weight=1)
frame.rowconfigure(1,weight=1)

entry=tk.Entry(frame)
entry.grid(row=1,column=0,sticky="new")
entry.bind("<Return>",readit) # type: ignore


entry_btn=tk.Button(frame,text="go go go!",command=readit)
entry_btn.grid(row=1,column=1,sticky="new")

file_btn=tk.Button(frame,text="select a new file",command=newfile)
file_btn.grid(row=2,column=2,sticky="new")

file_lbl=tk.Label(frame,text="No file selected")
file_lbl.grid(row=1,column=2,sticky="new")

title=tk.Label(frame,text="open a file in the bottom right")
title.grid(row=0,column=0,sticky="new")

prime_it_be=tk.Label(frame,text="")
prime_it_be.grid(row=2,column=0,sticky="new")

maxnum_disp=tk.Label(frame,text="")
maxnum_disp.grid(row=0,column=1)

root.mainloop()
            
        
