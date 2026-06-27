# Staircase problem
# --> Given an input array of integers, arrange the numbers into a list of lists with each list having one more element than the last
import requests

response = requests.get("https://docs.google.com/document/d/e/2PACX-1vTMOmshQe8YvaRXi6gEPKKlsC6UpFJSMAk4mQjLm_u1gmHdVVTaeh7nBNFBRlui0sTZ-snGwZM4DBCT/pub")

content = response.text

print(content)