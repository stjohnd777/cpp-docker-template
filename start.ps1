param (
    [Parameter(Mandatory=$true)]
    [string]$ImageName
)

# Get UID/GID equivalents for Windows (emulated as 1000/1000)
$USER_ID = 1000
$GROUP_ID = 1000

# Get user profile and working directory
$HOME_DIR = $env:USERPROFILE
$PWD = Get-Location

# Docker run command
docker run -it --rm `
    -e USER_ID=$USER_ID `
    -e GROUP_ID=$GROUP_ID `
    -v "$HOME_DIR\.ssh:/home/dev/.ssh:ro" `
    -v "$PWD:/workspace" `
    -p 8080:8080 `
    --name cpp-dev `
    $ImageName


# If you get an execution policy error, allow script execution temporarily:
# Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass