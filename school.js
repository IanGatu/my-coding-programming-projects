const grades = [91,66,77, 84,66];
const search = 91;

function searchGrades(grades,search){
    for(let i=0; i<grades.length; i++){
        if (grades[i]===search){
            console.log("the grade exists!");
            console.log("the grade is at index: " + i);
            console.log("the grade is: " + grades[i]);
            break;
            
        }

        else {
            console.log("the grade doesn't exist!");
            break;
          }

        
    }
}

searchGrades(grades,search);